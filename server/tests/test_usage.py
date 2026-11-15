"""Global estimation-time budget (blp_api/usage.py)."""

from __future__ import annotations

from datetime import datetime, timezone

from blp_api import create_app
from blp_api.config import Config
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
    path = tmp_path / "usage.json"
    at(UsageBudget(100, 1000, str(path)), "2026-11-15T10:00").record(70)
    restarted = at(UsageBudget(100, 1000, str(path)), "2026-11-15T11:00")
    assert restarted.snapshot()["day_seconds"] == 70
    restarted.record(40)
    assert restarted.check() is not None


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
