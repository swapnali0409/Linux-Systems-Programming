# Day 02 - Linux Process Management

## Objective

Understand Linux process creation, scheduling, memory
isolation, synchronization, signal handling and job control
through practical C programming exercises.

## Concepts Covered

- Program versus process
- PID, PPID and Process Control Block
- Linux process states
- The /proc virtual filesystem
- Process creation using fork()
- Copy-on-Write and virtual memory
- Process synchronization using wait() and waitpid()
- Blocking and non-blocking execution
- Zombie and orphan processes
- Process replacement using the exec() family
- Signal handling using sigaction()
- Graceful process termination
- Foreground and background processes
- Shell job control and daemon processes

## Practical Programs

| Program | Objective |
|---|---|
| process_demo.c | Inspect PID, PPID and process states |
| fork_demo.c | Create parent and child processes |
| cow_demo.c | Demonstrate process memory isolation |
| wait_demo.c | Collect child termination status |
| waitpid_demo.c | Demonstrate non-blocking synchronization |
| zombie_demo.c | Create and reap a temporary zombie |
| orphan_demo.c | Observe process reparenting |
| exec_demo.c | Replace the current program |
| process_execution.c | Combine fork, exec and waitpid |
| signal_demo.c | Implement graceful shutdown |

## Compilation

Run from the repository root:

    gcc -Wall -Wextra day02/fork_demo.c -o /tmp/fork_demo
    /tmp/fork_demo

Use the same compilation approach for other examples.

## Observed Practical Results

- Process state S verified using ps and /proc.
- Parent and child PIDs verified after fork().
- Independent variable values observed after fork():
  parent x = 10, child x = 20.
- Identical virtual addresses observed in both processes.
- Child exit status 42 successfully collected using wait().

These are recorded observations from the learning session.
The remaining examples demonstrate the additional concepts.

## Industrial Application - NetGuard-RT

Process management concepts were previously applied in
NetGuard-RT using:

- fork() for child process creation.
- execl() for laboratory firewall command execution.
- waitpid() for collecting command execution results.
- Child process reaping to prevent persistent zombies.
- SIGINT and SIGTERM for graceful shutdown.
- systemd for service supervision and recovery.

## Environment

- Ubuntu Linux running in VirtualBox
- GCC compiler
- C programming language
- POSIX interfaces
- Git and GitHub

## Learning Progress

Day 2 theory completed on 1 January 2027.
