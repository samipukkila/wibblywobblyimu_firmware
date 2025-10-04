FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install --no-install-recommends -y \
    clang-format \
    clang-tidy \
    doxygen \
    graphviz \
    git \
    && rm -rf /var/lib/apt/lists/* \
    && apt-get clean

RUN groupadd -r analyzer && useradd -r -g analyzer analyzer

WORKDIR /workspace

USER analyzer

RUN clang-format --version && doxygen --version
