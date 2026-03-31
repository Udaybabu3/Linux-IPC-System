#!/bin/bash
cd "$(dirname "$0")/.."

mkdir -p build && cd build
cmake ..
make
cd ..

echo "Running Shared Memory App..."
./build/shared_memory_app $1
