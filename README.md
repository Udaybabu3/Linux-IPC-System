# Linux IPC System - POSIX Message Queues & Shared Memory

A high-performance inter-process communication (IPC) project comparing two fundamental POSIX mechanisms: Shared Memory and Message Queues. This repository evaluates throughput, synchronization constraints, memory safety, and system-level bottlenecks via a robust producer-consumer model.

## Features

* IPC comparison (Shared Memory vs Message Queue)
* 2 Producer + 2 Consumer model
* Deadlock detection and resolution
* Performance benchmarking

## Architecture Overview

```text
+--------------+       IPC Channel        +--------------+
|              |     [Circular Buffer]    |              |
| Producer 1 --+---> [ Msg | Msg | Msg ] -+--> Consumer 1|
|              |     [---------------]    |              |
| Producer 2 --+---> [ Msg | Msg | Msg ] -+--> Consumer 2|
|              |                          |              |
+--------------+                          +--------------+
```

## Build Instructions

```bash
mkdir build && cd build
cmake ..
make
```

## How to Run

### Shared Memory Version
```bash
./build/shared_memory_app [num_messages]
```

### Message Queue Version
```bash
./build/message_queue_app [num_messages]
```

### Automated Benchmark
```bash
./build/benchmark 1000000
```

## Benchmark Results

| Method | Throughput | Latency |
| --- | --- | --- |
| Shared Memory | ~5.3M msg/s | Low |
| Message Queue | ~200K msg/s | Higher |

## Key Learnings

* **Why shared memory is faster:** Shared memory (`mmap`) entirely bypasses the kernel during message transfer, achieving zero-copy communication. Message Queues copy data twice (user space to kernel, and kernel to user space).
* **Synchronization challenges:** Without kernel management, shared memory necessitates strict, manual synchronization using atomic variables or POSIX semaphores.
* **Debugging deadlocks:** Incorrect semaphore ordering (e.g., locking a mutex before verifying a slot exists) creates circular waiting paths. Establishing safe reservation patterns is critical.
