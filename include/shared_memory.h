#ifndef SHARED_MEMORY_H
#define SHARED_MEMORY_H

#include "ipc_common.h"
#include <string>
#include <semaphore.h>
#include <stdexcept>
#include <cstddef>
#include <sys/types.h>

constexpr size_t SHM_BUFFER_SIZE = 1024;

// Control block stored in shared memory
struct ShmControlBlock {
    sem_t sem_mutex;      // Binary semaphore for exclusive access to buffer
    sem_t sem_empty;      // Counting semaphore for empty slots
    sem_t sem_full;       // Counting semaphore for filled slots

    size_t head;          // Write index
    size_t tail;          // Read index
    
    Message buffer[SHM_BUFFER_SIZE];
};

class SharedMemoryIPC {
public:
    SharedMemoryIPC(const std::string& name, bool is_creator);
    ~SharedMemoryIPC();

    void send(const Message& msg);
    Message receive();

private:
    std::string shm_name;
    bool is_creator;
    int shm_fd;
    ShmControlBlock* control_block;

    void cleanup();
};

#endif // SHARED_MEMORY_H
