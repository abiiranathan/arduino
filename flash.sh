#!/usr/bin/env bash

set -eux pipefail

mkdir -p build
cd build

# Configure with CMake
cmake ..

cmake --build .

cmake --build . --target flash