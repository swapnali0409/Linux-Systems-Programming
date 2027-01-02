# Day 04 - Memory Management, Networking and Debugging

## Objective

Understand Linux process memory management, dynamic
allocation, virtual memory, network socket programming,
I/O multiplexing and software debugging.

## Topics Covered

- Process memory layout: text, data, BSS, heap and stack
- Static and dynamic memory allocation
- malloc, calloc, realloc and free
- Memory leaks, dangling pointers and double free
- Buffer overflow and segmentation faults
- Virtual memory, physical memory, MMU and TLB
- Paging, demand paging and page faults
- Linux memory monitoring and swap
- TCP and UDP socket programming
- Blocking and nonblocking I/O
- select, poll and epoll
- GDB, Valgrind, sanitizers, strace and ltrace

## Practical Programs

| Program | Purpose |
|---|---|
| memory_layout_demo.c | Inspect process memory sections |
| dynamic_memory_demo.c | Dynamic allocation and release |
| memory_error_demo.c | Intentional memory error demonstrations |
| paging_demo.c | Demand paging and page faults |
| socket_demo.c | TCP and UDP socket creation |
| tcp_server.c | TCP server |
| tcp_client.c | TCP client |
| udp_server.c | UDP server |
| udp_client.c | UDP client |
| nonblocking_demo.c | Nonblocking I/O and readiness monitoring |
| debug_demo.c | GDB and segmentation fault demonstrations |

## Validation Results

- All 11 C programs compiled successfully.
- Intentional use-after-free warnings were observed.
- TCP communication succeeded on localhost port 8085.
- UDP communication succeeded on localhost port 8086.
- TCP and UDP clients and servers exited successfully.
- select, poll and epoll readiness detection succeeded.
- strace and ltrace execution was verified.
- Dynamic memory allocation passed ASan and UBSan
  testing without reported errors.

## Demand Paging Experiment

Page size: 4096 bytes

| Stage | Peak RSS (KiB) | Minor page faults |
|---|---:|---:|
| Before allocation | 1384 | 71 |
| After allocating 100 MiB | 1384 | 72 |
| After accessing memory | 103784 | 25671 |

No major page faults were observed.

The experiment demonstrated that virtual memory allocation
does not necessarily result in immediate physical RAM usage.

## Connection with NetGuard-RT

- Linux packet processing and network protocol analysis.
- Modbus TCP communication.
- Nonblocking UART communication.
- Serial telemetry monitoring using select.
- Memory and CPU performance benchmarking.
- Sanitizer-based security validation.
- Packet buffer validation and memory safety.

## Validation Limitations

Valgrind installation was blocked by an Ubuntu
package mirror timeout.

Runtime results for intentional memory errors and GDB
crash analysis are not recorded in this validation summary.

The examples are educational demonstrations rather than
production-ready networking applications.

Date: 2 January 2027
