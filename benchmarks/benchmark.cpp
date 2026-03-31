#include "ipc_common.h"
#include "shared_memory.h"
#include "message_queue.h"
#include <iostream>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#include <chrono>

using namespace std::chrono;

void run_throughput(const std::string& type, int total_messages) {
    auto start = high_resolution_clock::now();

    std::vector<pid_t> pids;
    int num_producers = NUM_PRODUCERS;
    int num_consumers = NUM_CONSUMERS;

    for (int i = 0; i < num_consumers; ++i) {
        if (fork() == 0) {
            if (type == "shm") run_consumer_shm(i, total_messages / num_consumers);
            else run_consumer_mq(i, total_messages / num_consumers);
            exit(0);
        }
    }

    for (int i = 0; i < num_producers; ++i) {
        if (fork() == 0) {
            if (type == "shm") run_producer_shm(i, total_messages / num_producers);
            else run_producer_mq(i, total_messages / num_producers);
            exit(0);
        }
    }

    for (int i = 0; i < num_producers + num_consumers; ++i) {
        wait(NULL);
    }

    auto end = high_resolution_clock::now();
    double elapsed = duration_cast<duration<double>>(end - start).count();

    std::cout << type << "_throughput:" << (total_messages / elapsed) << "\n";
    std::cout << type << "_latency_avg_ns:" << ((elapsed * 1e9) / total_messages) << "\n";
}

int main(int argc, char* argv[]) {
    int total_messages = 1000000;
    if (argc > 1) total_messages = std::stoi(argv[1]);

    std::cout << "Starting benchmark with " << total_messages << " messages...\n";

    // Run SHM Benchmark
    {
        SharedMemoryIPC ipc(SHM_NAME, true);
        run_throughput("shm", total_messages);
    }

    // Run MQ Benchmark
    // For MQ to support 1M total fast enough without overflowing default limits,
    // we use a reasonable max_msgs 10 for the queue size.
    {
        MessageQueueIPC ipc(MQ_NAME, true, 10);
        run_throughput("mq", total_messages);
    }

    return 0;
}
