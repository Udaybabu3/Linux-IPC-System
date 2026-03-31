#include "ipc_common.h"
#include "shared_memory.h"
#include "message_queue.h"
#include <iostream>

void run_producer_shm(int producer_id, int num_messages) {
    try {
        SharedMemoryIPC ipc(SHM_NAME, false); // is_creator = false
        for (int i = 0; i < num_messages; ++i) {
            Message msg(producer_id * 10000000ULL + i, "Hello from SHM producer " + std::to_string(producer_id));
            ipc.send(msg);
        }
    } catch (const std::exception& e) {
        std::cerr << "SHM Producer " << producer_id << " error: " << e.what() << "\n";
    }
}

void run_producer_mq(int producer_id, int num_messages) {
    try {
        MessageQueueIPC ipc(MQ_NAME, false); // is_creator = false
        for (int i = 0; i < num_messages; ++i) {
            Message msg(producer_id * 10000000ULL + i, "Hello from MQ producer " + std::to_string(producer_id));
            ipc.send(msg);
        }
    } catch (const std::exception& e) {
        std::cerr << "MQ Producer " << producer_id << " error: " << e.what() << "\n";
    }
}
