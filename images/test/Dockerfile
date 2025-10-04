FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install --no-install-recommends -y \
    cmake \
    build-essential \
    gcc \
    g++ \
    ninja-build \
    git \
    valgrind \
    && rm -rf /var/lib/apt/lists/* \
    && apt-get clean

RUN groupadd -r testuser && useradd -r -g testuser testuser

WORKDIR /workspace

USER testuser

RUN gcc --version && g++ --version
