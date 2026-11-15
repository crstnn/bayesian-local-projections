# syntax=docker/dockerfile:1
# Backend image for Cloud Run: compiles the MATLAB Coder generated C with gcc
# (no MATLAB, no VM) and serves the Flask API with gunicorn.

FROM python:3.14-slim AS build
RUN apt-get update \
 && apt-get install -y --no-install-recommends gcc libc6-dev \
 && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY blp_c/ blp_c/
RUN python blp_c/build_lib.py

FROM python:3.14-slim
ENV PYTHONUNBUFFERED=1 \
    PYTHONDONTWRITEBYTECODE=1 \
    APP_ENV=production \
    BLP_LIB_PATH=/app/blp_c/build/libblp.so
WORKDIR /app
COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt
COPY --from=build /app/blp_c/build/libblp.so blp_c/build/libblp.so
COPY blp_api/ blp_api/
COPY wsgi.py .env.production ./
RUN useradd --uid 10001 --no-create-home app
USER app
# One process (in-memory cache and run slots), threads for concurrent
# requests; --timeout 0 because estimation responses stream for minutes.
CMD exec gunicorn --bind ":${PORT:-8080}" --workers 1 --threads 8 --timeout 0 wsgi:app
