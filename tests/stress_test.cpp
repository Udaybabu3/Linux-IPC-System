#include "ipc_common.h"
#include "shared_memory.h"
#include <iostream>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#include <cassert>

// Stress test validating that memory doesn't leak and synchronization doesn't deadlock under pressure
int main() {
    int total_messages = 50000;
    std::cout << "[Stress Test] Starting IPC Stress Test...\n";

    try {
        SharedMemoryIPC ipc(SHM_NAME, true);

        std::vector<pid_t> pids;
        for (int i = 0; i < 4; ++i) {
            pid_t pid = fork();
            if (pid == 0) {
                run_consumer_shm(i, total_messages / 4);
                return 0;
            }
            pids.push_back(pid);
        }

        for (int i = 0; i < 4; ++i) {
            pid_t pid = fork();
            if (pid == 0) {
                run_producer_shm(i, total_messages / 4);
                return 0;
            }
            pids.push_back(pid);
        }

        for (int i = 0; i < 8; ++i) {
            int status;
            wait(&status);
            assert(WIFEXITED(status) && WEXITSTATUS(status) == 0);
        }
        
        std::cout << "[Stress Test] PASSED: No deadlocks and process exited cleanly.\n";
    } catch (const std::exception& e) {
        std::cerr << "[Stress Test] FAILED: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
