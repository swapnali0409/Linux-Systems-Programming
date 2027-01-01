# Day 03 - Linux Multithreading, Synchronization and IPC

## Objective

Understand POSIX multithreading, thread synchronization,
resource management and inter-process communication
through practical C programming.

## Topics Covered

- Process versus thread
- Concurrency and parallelism
- POSIX thread creation
- Thread joining and detaching
- Race conditions and critical sections
- Mutexes and counting semaphores
- Condition variables
- Thread-safe circular buffers
- Producer-consumer architecture
- Deadlock prevention
- Starvation and priority inversion
- Unnamed pipes and named pipes
- POSIX shared memory
- POSIX message queues

## Practical Programs

| Source file | Objective |
|---|---|
| thread_demo.c | Thread creation and PID/TID inspection |
| thread_lifecycle.c | Joinable and detached threads |
| race_demo.c | Race condition and mutex protection |
| semaphore_demo.c | Counting semaphore |
| condition_demo.c | Event-driven synchronization |
| producer_consumer.c | Thread-safe bounded circular queue |
| deadlock_demo.c | Deadlock demonstration and prevention |
| pipe_demo.c | Parent-child IPC |
| fifo_demo.c | Named pipe communication |
| shared_memory_demo.c | POSIX shared memory |
| message_queue_demo.c | Priority-based message exchange |

## Recorded Validation Results

- All 11 C programs compiled successfully.
- Three threads shared one PID and had distinct TIDs.
- Joinable worker returned a result of 50.
- Counting semaphore limited resource access to two threads.
- Condition variable transferred data value 100.
- Producer-consumer processed all eight items.
- Final circular queue count was zero.
- Unsynchronized counter observed: 1000000.
- Mutex-protected counter: 2000000.
- Intentional deadlock stopped with timeout status 124.
- Consistent lock ordering prevented deadlock.
- Unnamed and named pipe communication validated.
- Shared memory modification visible to parent process.
- Priority 10 message received before priority 1 message.

## Important Notes

The unprotected race demonstration intentionally contains
a C data race and undefined behavior. Its observed result
is not guaranteed on every execution.

The deadlock demonstration is intentionally bounded using
the Linux timeout command.

## Industrial Application - NetGuard-RT

These concepts were applied in NetGuard-RT through:

- POSIX packet capture and analysis threads.
- Mutex-protected circular packet queues.
- Condition-variable synchronization.
- Graceful thread termination.
- Linux kernel FIFO security event communication.
- STM32 FreeRTOS message queues and security tasks.

## Environment

- Ubuntu Linux
- VirtualBox
- GCC
- POSIX threads and IPC interfaces

## Completion Date

2 January 2027
