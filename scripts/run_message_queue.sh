#!/bin/bash
cd "$(dirname "$0")/.."

mkdir -p build && cd build
cmake ..
make
cd ..

echo "Running Message Queue App..."
./build/message_queue_app $1
