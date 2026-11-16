from blp_api import create_app
from blp_api.asgi import WsgiToAsgi

app = create_app()
# Production: gunicorn's ASGI worker over HTTP/2 (see blp_api/asgi.py and the Dockerfile)
asgi_app = WsgiToAsgi(app)

if __name__ == "__main__":
    # Local development only (production runs gunicorn): restart on code
    # changes, but keep the interactive debugger off.
    app.run(port=8080, debug=False, threaded=True, use_reloader=True)
