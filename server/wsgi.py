from blp_api import create_app

app = create_app()

if __name__ == "__main__":
    # Local development only (production runs gunicorn): restart on code
    # changes, but keep the interactive debugger off.
    app.run(port=8080, debug=False, threaded=True, use_reloader=True)
