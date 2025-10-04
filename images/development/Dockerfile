FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install --no-install-recommends -y \
    python3 \
    cmake \
    gcc-arm-none-eabi \
    libnewlib-arm-none-eabi \
    ninja-build \
    git \
    clang-format \
    doxygen \
    graphviz \
    gcc \
    g++ \
    && rm -rf /var/lib/apt/lists/* \
    && apt-get clean

RUN groupadd -r builduser && useradd -r -g builduser builduser

WORKDIR /workspace

USER builduser


RUN arm-none-eabi-gcc --version && cmake --version && python3 --version && gcc --version
