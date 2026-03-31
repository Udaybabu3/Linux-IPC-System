# Debugging Synchronization and Memory

During the implementation of the Shared Memory Producer-Consumer queue, race conditions and deadlocks are the primary threats.

## 1. Deadlock Scenario & Root Cause

A textbook deadlock occurred in early designs when we incorrectly ordered our semaphore acquisition.

### The WRONG Way (Deadlock)
If a Producer locks the **Mutex** *before* verifying there is an **Empty** slot:
```cpp
// INCORRECT PRODUCER
sem_wait(&control_block->sem_mutex); // 1. Acquired MUTEX lock
sem_wait(&control_block->sem_empty); // 2. Wait for EMPTY slot

// ... write to buffer ...

sem_post(&control_block->sem_mutex);
sem_post(&control_block->sem_full);
```

**Scenario:**
- The buffer is **FULL**. (`sem_empty` = 0)
- Producer acquires `sem_mutex`.
- Producer waits on `sem_empty` and blocks, holding the `sem_mutex`.
- A Consumer tries to consume a message to free up a slot, but blocks waiting for `sem_mutex`. 
- **Result:** Deadlock. 

### The FIXED Way
The resource count semaphores (`sem_empty` / `sem_full`) MUST be waited upon before locking the MUTEX binary semaphore.

```cpp
// CORRECT PRODUCER
sem_wait(&control_block->sem_empty); // 1. Secure an EMPTY slot first
sem_wait(&control_block->sem_mutex); // 2. Safely acquire MUTEX

// ... write to buffer ...

sem_post(&control_block->sem_mutex); // 3. Release MUTEX
sem_post(&control_block->sem_full);  // 4. Signal FULL slot
```
By reserving the slot *before* locking the critical section, we eliminate circular dependencies.

## 2. Race Conditions Root Cause

If we only used `sem_empty` and `sem_full` and completely forgot `sem_mutex`, a race condition would occur when Producer 1 and Producer 2 both find an empty slot and try to increment the `head` pointer simultaneously:
```cpp
// Without Mutex (Race Condition)
control_block->buffer[control_block->head] = msg;
control_block->head = (control_block->head + 1) % MAX;
```
If both threads execute `buffer[head] = msg` before `head` is incremented, one message overwrites the other, and a message is lost.

## 3. Valgrind Memory Safety
By leveraging modern C++ RAII:
- Constructors perform `shm_open` + `mmap`.
- Destructors guarantee `munmap` + `close` + `shm_unlink`.
- Stress testing under `valgrind --leak-check=full` proves `0 bytes definitely lost`.
