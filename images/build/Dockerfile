FROM ubuntu:24.04

RUN apt-get update && apt-get install --no-install-recommends -y \
    cmake \
    gcc-arm-none-eabi \
    libnewlib-arm-none-eabi \
    ninja-build && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
