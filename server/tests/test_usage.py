"""Global estimation-time budget (blp_api/usage.py)."""

from __future__ import annotations

from datetime import datetime, timezone

from blp_api import create_app
from blp_api.config import Config
from blp_api import usage
from blp_api.usage import UsageBudget
from tests.closeness import FIXTURES, Fixture
from tests.test_api_closeness import payload_from_fixture


def at(budget: UsageBudget, when: str) -> UsageBudget:
    budget._now = lambda: datetime.fromisoformat(when).replace(tzinfo=timezone.utc)
    return budget


def test_daily_budget_resets_next_day():
    b = at(UsageBudget(per_day=100, per_month=1000), "2026-11-15T10:00")
    assert b.check() is None
    b.record(100)
    assert "today" in b.check()
    at(b, "2026-11-16T00:00")
    assert b.check() is None


def test_monthly_budget_wins_and_resets_on_the_first():
    b = at(UsageBudget(per_day=0, per_month=50), "2026-11-30T23:00")
    b.record(60)
    assert "month" in b.check()
    at(b, "2026-12-01T00:00")
    assert b.check() is None and b.snapshot()["month_seconds"] == 0


def test_totals_survive_a_restart(tmp_path):
    at(UsageBudget(100, 1000, str(tmp_path), instance="a"), "2026-11-15T10:00").record(70)
    restarted = at(UsageBudget(100, 1000, str(tmp_path), instance="b"), "2026-11-15T11:00")
    assert restarted.snapshot()["day_seconds"] == 70
    restarted.record(40)
    assert restarted.check() is not None


def test_instances_share_one_budget_without_writing_the_same_file(tmp_path):
    one = at(UsageBudget(100, 1000, str(tmp_path), instance="one"), "2026-11-15T10:00")
    two = at(UsageBudget(100, 1000, str(tmp_path), instance="two"), "2026-11-15T10:00")
    one.record(60)
    assert two.check() is None and two.snapshot()["day_seconds"] == 60
    two.record(45)
    assert "today" in one.check() and "today" in two.check()
    assert sorted(p.name for p in tmp_path.iterdir()) == ["one.json", "two.json"]


def test_files_from_earlier_months_are_dropped(tmp_path):
    at(UsageBudget(0, 1000, str(tmp_path), instance="old"), "2026-10-31T23:00").record(999)
    now = at(UsageBudget(0, 1000, str(tmp_path), instance="new"), "2026-11-01T01:00")
    assert now.check() is None and now.snapshot()["month_seconds"] == 0
    assert not (tmp_path / "old.json").exists()


def test_many_files_add_up_and_an_unreadable_one_is_skipped(tmp_path):
    for i in range(40):
        at(UsageBudget(1000, 1000, str(tmp_path), f"instance-{i}"), "2026-11-15T10:00").record(i)
    (tmp_path / "broken.json").write_text("{", encoding="utf-8")
    total = at(UsageBudget(1000, 1000, str(tmp_path), "new"), "2026-11-15T10:00").snapshot()
    assert total["day_seconds"] == total["month_seconds"] == sum(range(40))


def test_refusals_say_when_the_budget_resets():
    day = at(UsageBudget(10, 0), "2026-11-15T21:00")
    day.record(10)
    assert "00:00 UTC, in about 3 hours" in day.check()
    month = at(UsageBudget(0, 10), "2026-11-20T09:00")
    month.record(10)
    assert "01 December" in month.check()


def test_zero_means_unlimited():
    b = UsageBudget(0, 0)
    b.record(10**9)
    assert b.check() is None


def test_run_is_refused_when_budget_is_used():
    app = create_app(Config(run_seconds_per_day=1, fred_api_key="x"))
    client = app.test_client()
    # Spend the budget through the app's own instance, found via the health view's closure
    usage = next(c.cell_contents for c in app.view_functions["health"].__closure__
                 if isinstance(c.cell_contents, UsageBudget))
    usage.record(5)
    resp = client.post("/api/run", json=payload_from_fixture(Fixture.load(FIXTURES / "nz_baseline.json")))
    assert resp.status_code == 503
    assert "today" in resp.get_json()["error"]
    assert client.get("/api/health").get_json()["usage"]["day_seconds"] == 5


def test_an_unavailable_folder_falls_back_to_memory(tmp_path):
    blocked = tmp_path / "file"
    blocked.write_text("not a folder")
    b = UsageBudget(10, 0, str(blocked / "usage"))
    assert b.directory is None
    b.record(10)
    assert "today" in b.check()


def test_other_instances_are_read_again_only_after_the_refresh_interval(tmp_path, monkeypatch):
    clock = [1000.0]
    monkeypatch.setattr(usage.time, "monotonic", lambda: clock[0])
    one = at(UsageBudget(100, 1000, str(tmp_path), instance="one"), "2026-11-15T10:00")
    two = at(UsageBudget(100, 1000, str(tmp_path), instance="two"), "2026-11-15T10:00")
    one.record(30)
    assert two.snapshot()["day_seconds"] == 30
    one.record(30)
    assert two.snapshot()["day_seconds"] == 30
    clock[0] += usage.OTHER_INSTANCES_REFRESH_SECONDS + 1
    assert two.snapshot()["day_seconds"] == 60
