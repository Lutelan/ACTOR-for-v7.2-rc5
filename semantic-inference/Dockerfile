FROM debian:bookworm

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates wget lsb-release gnupg software-properties-common cmake flex bison bc libelf-dev libssl-dev build-essential\
    && rm -rf /var/lib/apt/lists/*

# Install the versioned LLVM 17 toolchain for Debian Bookworm.
RUN wget -qO /tmp/llvm.sh https://apt.llvm.org/llvm.sh \
    && chmod +x /tmp/llvm.sh \
    && /tmp/llvm.sh 17 \
    && apt-get update \
    && apt-get install -y --no-install-recommends llvm-17-dev clang-17 \
    && rm -rf /var/lib/apt/lists/* /tmp/llvm.sh

ADD ktypes.cpp CMakeLists.txt actor_static.config /plugin/
WORKDIR /plugin/

# Build ACTOR's pass using LLVM 17's CMake files.
RUN cmake -S . -B build \
    -DLLVM_DIR=/usr/lib/llvm-17/lib/cmake/llvm \
    -DCMAKE_C_COMPILER=clang-17 \
    -DCMAKE_CXX_COMPILER=clang++-17 \
    && cmake --build build -j2

# Explicitly use Clang 17; don't rely on whichever version "clang" points to.
RUN printf '%s\n' \
    '#!/bin/sh' \
    'exec clang-17 -g -fpass-plugin=/plugin/build/libktypesPass.so "$@"' \
    > /usr/local/bin/clang-ktypes \
    && chmod +x /usr/local/bin/clang-ktypes

CMD ["make", "-C", "/kernel", "-j2", "CC=clang-ktypes"]
