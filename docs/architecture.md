# Architecture: Linux IPC System

The purpose of this document is to detail the structure and flow of the high-performance IPC implementation using POSIX features.

## Producer-Consumer Workflow

```text
+--------------+       IPC Channel        +--------------+
|              |     [Circular Buffer]    |              |
| Producer 1 --+---> [ Msg | Msg | Msg ] -+--> Consumer 1|
|              |     [---------------]    |              |
| Producer 2 --+---> [ Msg | Msg | Msg ] -+--> Consumer 2|
|              |                          |              |
+--------------+                          +--------------+
```

### 1. Shared Memory (`shm_open`, `mmap`)
- A shared memory segment is created by the "creator" process.
- The segment maps an entire `ShmControlBlock` which contains:
  - POSIX Mutex Semaphore (`sem_mutex`): Ensures atomic read/write on the buffer.
  - POSIX Empty Semaphore (`sem_empty`): Counts available empty slots.
  - POSIX Full Semaphore (`sem_full`): Counts available populated slots.
  - Head/Tail pointers and the Circular Buffer `[1024]` array.
- This creates incredibly fast zero-copy IPC (from the OS perspective), limited only by User-Space memory speeds and Semaphore synchronization.

### 2. Message Queues (`mq_open`)
- Leverages Linux Kernel's internal POSIX Message Queue implementation.
- Producers use `mq_send`, and consumers use `mq_receive`.
- All synchronization, bounds checking, and sleeping when full/empty are handled transparently by the Linux kernel.
- There is a "kernel boundary" crossed every time a send/receive happens, meaning explicit memory copying into kernel space, and then back into the receiver's user space.

## Design Choices
- **Process Spawning**: Uses `fork()` to generate 2 instances of producers and consumers so we accurately benchmark multi-process contention.
- **RAII Structures**: `SharedMemoryIPC` and `MessageQueueIPC` C++ wrappers guarantee deterministic destruction: closing file descriptors, unmapping `mmap` segments, and deleting queues via `mq_unlink`.
