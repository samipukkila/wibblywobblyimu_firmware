FROM ubuntu:24.04

RUN apt-get update && apt-get install --no-install-recommends -y \
    clang-format \
    doxygen \
    graphviz \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
