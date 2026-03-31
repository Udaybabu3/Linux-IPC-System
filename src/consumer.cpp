#include "ipc_common.h"
#include "shared_memory.h"
#include "message_queue.h"
#include <iostream>

void run_consumer_shm(int consumer_id, int num_messages) {
    try {
        SharedMemoryIPC ipc(SHM_NAME, false); // is_creator = false
        for (int i = 0; i < num_messages; ++i) {
            Message msg = ipc.receive();
            // Optional: Volatile read or checksum to prevent optimization
            volatile uint64_t id = msg.id;
            (void)id; // Suppress unused warning
        }
    } catch (const std::exception& e) {
        std::cerr << "SHM Consumer " << consumer_id << " error: " << e.what() << "\n";
    }
}

void run_consumer_mq(int consumer_id, int num_messages) {
    try {
        MessageQueueIPC ipc(MQ_NAME, false); // is_creator = false
        for (int i = 0; i < num_messages; ++i) {
            Message msg = ipc.receive();
            volatile uint64_t id = msg.id;
            (void)id;
        }
    } catch (const std::exception& e) {
        std::cerr << "MQ Consumer " << consumer_id << " error: " << e.what() << "\n";
    }
}
