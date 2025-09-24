FROM ubuntu:24.04

RUN apt-get update && apt-get install --no-install-recommends -y \
    cmake \
    build-essential \
    gcc \
    g++ \
    ninja-build && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
