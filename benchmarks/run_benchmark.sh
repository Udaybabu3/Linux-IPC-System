#!/bin/bash

# run_benchmark.sh
cd "$(dirname "$0")/.."

mkdir -p benchmarks/results

echo "Compiling..."
mkdir -p build && cd build
cmake ..
make
cd ..

echo "Running benchmarks..."
./build/benchmark 1000000 > benchmarks/results/raw_output.txt

# Extract Throughput
grep "shm_throughput" benchmarks/results/raw_output.txt | cut -d':' -f2 > benchmarks/results/throughput_shm.txt
grep "mq_throughput" benchmarks/results/raw_output.txt | cut -d':' -f2 > benchmarks/results/throughput_mq.txt

# Extract Latency
grep "shm_latency_avg_ns" benchmarks/results/raw_output.txt | cut -d':' -f2 > benchmarks/results/latency_shm.txt
grep "mq_latency_avg_ns" benchmarks/results/raw_output.txt | cut -d':' -f2 > benchmarks/results/latency_mq.txt

echo "======================================" > benchmarks/results/throughput.txt
echo "       Throughput Results           " >> benchmarks/results/throughput.txt
echo "======================================" >> benchmarks/results/throughput.txt
echo "Shared Memory: $(cat benchmarks/results/throughput_shm.txt) msg/sec" >> benchmarks/results/throughput.txt
echo "Message Queue: $(cat benchmarks/results/throughput_mq.txt) msg/sec" >> benchmarks/results/throughput.txt

echo "======================================" > benchmarks/results/latency.txt
echo "         Latency Results            " >> benchmarks/results/latency.txt
echo "======================================" >> benchmarks/results/latency.txt
echo "Shared Memory: $(cat benchmarks/results/latency_shm.txt) ns/msg" >> benchmarks/results/latency.txt
echo "Message Queue: $(cat benchmarks/results/latency_mq.txt) ns/msg" >> benchmarks/results/latency.txt

echo "Benchmarks completed. Results saved to benchmarks/results/"
cat benchmarks/results/throughput.txt
cat benchmarks/results/latency.txt
