#include "shared_memory.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <cstring>

SharedMemoryIPC::SharedMemoryIPC(const std::string& name, bool is_creator) 
    : shm_name(name), is_creator(is_creator), shm_fd(-1), control_block(nullptr) {

    int flags = O_RDWR;
    if (is_creator) {
        flags |= O_CREAT | O_EXCL;
    }

    shm_fd = shm_open(shm_name.c_str(), flags, 0666);
    if (shm_fd == -1) {
        if (!is_creator) {
            // Might not be created yet, retry isn't handled here for simplicity
        }
        throw std::runtime_error("shm_open failed");
    }

    if (is_creator) {
        if (ftruncate(shm_fd, sizeof(ShmControlBlock)) == -1) {
            cleanup();
            throw std::runtime_error("ftruncate failed");
        }
    }

    void* ptr = mmap(nullptr, sizeof(ShmControlBlock), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED) {
        cleanup();
        throw std::runtime_error("mmap failed");
    }

    control_block = static_cast<ShmControlBlock*>(ptr);

    if (is_creator) {
        // Initialize the semaphores
        // pshared = 1 (shared between processes)
        if (sem_init(&control_block->sem_mutex, 1, 1) == -1 ||
            sem_init(&control_block->sem_empty, 1, SHM_BUFFER_SIZE) == -1 ||
            sem_init(&control_block->sem_full, 1, 0) == -1) {
            cleanup();
            throw std::runtime_error("sem_init failed");
        }

        control_block->head = 0;
        control_block->tail = 0;
    }
}

SharedMemoryIPC::~SharedMemoryIPC() {
    cleanup();
}

void SharedMemoryIPC::cleanup() {
    if (control_block && control_block != MAP_FAILED) {
        if (is_creator) {
            sem_destroy(&control_block->sem_mutex);
            sem_destroy(&control_block->sem_empty);
            sem_destroy(&control_block->sem_full);
        }
        munmap(control_block, sizeof(ShmControlBlock));
        control_block = nullptr;
    }

    if (shm_fd != -1) {
        close(shm_fd);
        shm_fd = -1;
    }

    if (is_creator) {
        shm_unlink(shm_name.c_str());
    }
}

void SharedMemoryIPC::send(const Message& msg) {
    // Wait for an empty slot
    sem_wait(&control_block->sem_empty);
    
    // Lock the critical section
    sem_wait(&control_block->sem_mutex);

    // Critical Section: Write to buffer
    control_block->buffer[control_block->head] = msg;
    control_block->head = (control_block->head + 1) % SHM_BUFFER_SIZE;

    // Unlock the critical section
    sem_post(&control_block->sem_mutex);
    
    // Signal that a slot is full
    sem_post(&control_block->sem_full);
}

Message SharedMemoryIPC::receive() {
    Message msg;

    // Wait for a full slot
    sem_wait(&control_block->sem_full);
    
    // Lock the critical section
    sem_wait(&control_block->sem_mutex);

    // Critical Section: Read from buffer
    msg = control_block->buffer[control_block->tail];
    control_block->tail = (control_block->tail + 1) % SHM_BUFFER_SIZE;

    // Unlock the critical section
    sem_post(&control_block->sem_mutex);
    
    // Signal that a slot is empty
    sem_post(&control_block->sem_empty);

    return msg;
}
