#ifndef IPC_COMMON_H
#define IPC_COMMON_H

#include <cstdint>
#include <cstring>
#include <string>

// Global constants
constexpr int NUM_PRODUCERS = 2;
constexpr int NUM_CONSUMERS = 2;
constexpr size_t PAYLOAD_SIZE = 56; // 64 bytes total: 8 bytes id + 56 bytes data

// Message structure (exactly 64 bytes)
struct Message {
    uint64_t id;                        // 8 bytes
    char payload[PAYLOAD_SIZE];         // 56 bytes

    Message() : id(0) {
        std::memset(payload, 0, PAYLOAD_SIZE);
    }

    Message(uint64_t msg_id, const std::string& data) : id(msg_id) {
        std::memset(payload, 0, PAYLOAD_SIZE);
        std::strncpy(payload, data.c_str(), PAYLOAD_SIZE - 1);
    }
};

static_assert(sizeof(Message) == 64, "Message size must be exactly 64 bytes for benchmarking");

// IPC Names
const std::string SHM_NAME = "/my_shm_ipc";
const std::string MQ_NAME = "/my_mq_ipc";

// Producer/Consumer interfaces
void run_producer_shm(int producer_id, int num_messages);
void run_consumer_shm(int consumer_id, int num_messages);

void run_producer_mq(int producer_id, int num_messages);
void run_consumer_mq(int consumer_id, int num_messages);

#endif // IPC_COMMON_H
