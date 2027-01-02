# Linux Systems Programming

## Introduction

This repository documents my hands-on journey of learning
Linux system programming, embedded Linux, Linux kernel
programming and device driver development.

My objective is to understand how software interacts with
the operating system kernel and hardware through practical
implementation using C.

## Development Environment

- Operating System: Ubuntu 24.04 LTS
- Virtualization: Oracle VirtualBox
- Programming Language: C
- Compiler: GCC
- Debugging Tool: strace
- Version Control: Git and GitHub

## Learning Progress

| Phase | Topic | Status |
|---|---|---|
| Day 01 | File I/O and System Calls | Completed |
| Day 02 | Process Management | Planned |
| Day 03 | Threads, Synchronization and IPC | Planned |
| Day 04 | Memory and Socket Programming | Planned |
| Phase 02 | Embedded Linux Architecture | Planned |
| Phase 03 | Linux Kernel Programming | Planned |
| Phase 04 | Linux Device Drivers | Planned |

## Day 01 - Linux Fundamentals and File I/O

- Linux architecture
- User space and kernel space
- System calls
- File descriptors
- File permissions
- open(), read(), write() and close()
- File offsets using lseek()
- File appending
- Buffered and unbuffered I/O
- File descriptor duplication using dup() and dup2()
- I/O redirection
- System call tracing using strace

### Documentation

[Day 01 - Theory, Programs and Experimental Results](docs/Day01_File_IO.md)

### Practical Programs

The day01 directory contains seven C programs
demonstrating fundamental Linux system programming concepts.

## Related Project

[NetGuard-RT](https://github.com/swapnali0409/NetGuard-RT)

The knowledge gained through this repository will be
applied to improving NetGuard-RT, my industrial network
intrusion detection and prevention system prototype.

## Author

Swapnali Rathod

Electronics and Telecommunication Engineering

Pune Institute of Computer Technology (PICT)

## Status

Under active development.
This repository will be updated as I complete new topics
and practical experiments.

## Day 02 - Process Management

Linux process creation, Copy-on-Write, process synchronization,
zombie and orphan processes, exec(), signals, graceful shutdown
and shell job control.

- [Source code](day02/)
- [Detailed documentation](docs/Day02_Process_Management.md)

## Day 03 - Multithreading, Synchronization and IPC

POSIX threads, race conditions, mutexes, semaphores,
condition variables, producer-consumer queues, deadlock
prevention and Linux IPC mechanisms.

- [Source code](day03/)
- [Detailed documentation](docs/Day03_Multithreading_and_IPC.md)

## Day 04 - Memory Management, Networking and Debugging

Linux process memory, dynamic allocation, virtual memory,
demand paging, TCP/UDP socket programming, nonblocking I/O,
I/O multiplexing and debugging tools.

- [Source code](day04/)
- [Detailed documentation](docs/Day04_Memory_Networking_and_Debugging.md)
