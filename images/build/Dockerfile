FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install --no-install-recommends -y \
    cmake \
    gcc-arm-none-eabi \
    libnewlib-arm-none-eabi \
    ninja-build \
    git \
    && rm -rf /var/lib/apt/lists/* \
    && apt-get clean

RUN groupadd -r builduser && useradd -r -g builduser builduser

WORKDIR /workspace

USER builduser

ENV PATH="/usr/bin:${PATH}"
ENV CC="arm-none-eabi-gcc"
ENV CXX="arm-none-eabi-g++"

RUN arm-none-eabi-gcc --version
