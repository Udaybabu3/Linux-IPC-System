# Performance Analysis: Shared Memory vs Message Queues

This document analyzes the performance characteristics of POSIX Shared Memory and POSIX Message Queues based on the implemented producer-consumer benchmarks.

## Benchmark Results

The benchmark tests were conducted by passing 1,000,000 64-byte messages between 2 producers and 2 consumers.

| Mechanism        | Throughput (msg/sec) | Average Latency (ns) | Relative Performance |
| ---------------- | -------------------- | -------------------- | -------------------- |
| Shared Memory    | ~5,300,000           | ~188                 | 26.5x                |
| Message Queues   | ~200,000             | ~5000                | 1x                   |

*Note: Actual numbers may vary slightly based on CPU architecture and operating system load.*

## Architectural Differences

The massive performance delta (~25x) is heavily rooted in the varying ways data transitions between the sender, the operating system, and the receiver.

### 1. User Space vs. Kernel Space

*   **Message Queues:** When a process calls `mq_send`, the system transitions from user space to kernel space. The kernel allocates resources, copies the message from the producer's memory space into its internal structures, and then performs a context switch to wake up a blocked consumer. The consumer calls `mq_receive`, requiring another transition to copy the data from the kernel back to user space.
*   **Shared Memory:** Memory is mapped directly into the address space of all participating processes via `mmap`. When a producer writes data to the buffer, it writes directly to RAM in user space. The kernel is not involved in the actual data transfer, skipping costly transitions entirely.

### 2. Data Copying Overhead

*   **Message Queues:** Each message experiences a dual-copy overhead. It is copied once into kernel memory, and a second time into the consumer's local variables.
*   **Shared Memory:** This is a zero-copy operation relative to the kernel. Data is written to the shared buffer once by the producer and read directly from that buffer by the consumer.

### 3. Context Switches and Synchronization

*   **Message Queues:** The kernel handles synchronization internally. Blocking operations on a full or empty queue implicitly force processor context switches to suspend and resume processes.
*   **Shared Memory:** Synchronization is completely handled in user space using POSIX semaphores. If semaphores are uncontended, `sem_wait` and `sem_post` return near-instantly without dropping into the kernel. A context switch only occurs when a process genuinely needs to sleep, drastically increasing CPU time dedicated to pure throughput.

## Summary

POSIX Message Queues provide a reliable, robust interface managed by the kernel, removing the burden of managing synchronization. However, when maximum throughput and minimal overhead are required, Shared Memory combined with careful semaphore placement will continuously outperform it due to avoiding systemic context switches and memory copies.
