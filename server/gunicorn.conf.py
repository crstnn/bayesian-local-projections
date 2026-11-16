"""Gunicorn settings for production (Docker image) and the HTTP/2 tests.

Gunicorn reads this file from its working directory. One process: the run
queue lives in it (one per instance). The ASGI worker serves each HTTP/2
stream from Cloud Run (--use-http2) as its own task, so a long run doesn't
hold up other requests and a closed browser tab stops its run (see
blp_api/asgi.py). Cloud Run is the only peer that can reach the container,
hence "*" for the cleartext HTTP/2 it sends. No worker timeout: runs stream
for minutes; MAX_RUN_SECONDS and Cloud Run's request timeout bound them.
"""

import os

bind = f":{os.environ.get('PORT', '8080')}"
worker_class = "asgi"
workers = 1
timeout = 0
http_protocols = "h2,h1"
http2_cleartext = "both"
forwarded_allow_ips = "*"
wsgi_app = "wsgi:asgi_app"
# No gunicornc control socket: unused, and its default home ($HOME/.gunicorn)
# does not exist for the image's user, which logged an error at every start.
control_socket_disable = True
