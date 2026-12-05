# syntax=docker/dockerfile:1
# Backend image for Cloud Run: compiles the MATLAB Coder generated C with gcc and OpenBLAS
# (no MATLAB, no VM) and serves the Flask API with gunicorn over HTTP/2.

FROM python:3.15-slim AS build
RUN apt-get update \
 && apt-get install -y --no-install-recommends gcc libc6-dev libopenblas-dev liblapacke-dev \
 && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY blp_c/ blp_c/
RUN python blp_c/build_lib.py

FROM python:3.15-slim
RUN apt-get update \
 && apt-get install -y --no-install-recommends libopenblas0 liblapacke \
 && rm -rf /var/lib/apt/lists/*
# Cloud Run guarantees AVX2 and nothing newer, so OpenBLAS must not pick an AVX-512 kernel
ENV OPENBLAS_CORETYPE=Haswell \
    PYTHONUNBUFFERED=1 \
    PYTHONDONTWRITEBYTECODE=1 \
    APP_ENV=production \
    BLP_LIB_PATH=/app/blp_c/build/libblp.so
WORKDIR /app
COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt
COPY --from=build /app/blp_c/build/libblp.so blp_c/build/libblp.so
COPY blp_api/ blp_api/
COPY wsgi.py gunicorn.conf.py .env.production ./
# Compile the standard library and the app ahead of time: the base image ships
# without .pyc files and PYTHONDONTWRITEBYTECODE stops them being cached, so a
# cold start would otherwise compile every module it imports (pip has already
# compiled the installed packages).
RUN python -m compileall -q -j 0 "$(python -c 'import sysconfig; print(sysconfig.get_path("stdlib"))')" /app
RUN useradd --uid 10001 --no-create-home app
USER app
# Settings (ASGI worker, HTTP/2 to Cloud Run, port): gunicorn.conf.py
CMD ["gunicorn"]
