#include "ipc_common.h"
#include "shared_memory.h"
#include <iostream>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    int num_messages = 1000;
    if (argc > 1) {
        num_messages = std::stoi(argv[1]);
    }

    try {
        // Creator initializes shared memory and semaphores
        SharedMemoryIPC ipc(SHM_NAME, true);
        std::cout << "[Main] Shared memory and semaphores initialized.\n";
        std::cout << "[Main] Target: " << (num_messages * NUM_PRODUCERS) << " messages.\n";

        std::vector<pid_t> pids;

        // Fork consumers
        for (int i = 0; i < NUM_CONSUMERS; ++i) {
            pid_t pid = fork();
            if (pid == 0) {
                run_consumer_shm(i, num_messages * NUM_PRODUCERS / NUM_CONSUMERS);
                return 0;
            } else if (pid > 0) {
                pids.push_back(pid);
            }
        }

        // Fork producers
        for (int i = 0; i < NUM_PRODUCERS; ++i) {
            pid_t pid = fork();
            if (pid == 0) {
                run_producer_shm(i, num_messages);
                return 0;
            } else if (pid > 0) {
                pids.push_back(pid);
            }
        }

        // Wait for all children
        for (pid_t pid : pids) {
            waitpid(pid, nullptr, 0);
        }

        std::cout << "[Main] All producers and consumers finished cleanly.\n";
    } catch (const std::exception& e) {
        std::cerr << "[Main] Exception: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
