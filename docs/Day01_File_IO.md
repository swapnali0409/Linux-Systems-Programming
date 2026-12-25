# Linux System Programming — Day 01

**Day 01: Fundamentals, File I/O and System Call Tracing**

Swapnali Rathod  |  PICT, Electronics & Telecommunication Engineering

25 December 2026  |  Revision 1.0  |  Ubuntu 24.04 LTS, VirtualBox (x86-64)

### Learning outcome

Understand how a C program in user space requests services from the Linux kernel, manipulate file descriptors, redirect output and inspect actual system calls using strace. These foundations transfer directly to embedded Linux application development.

### Contents

| Section | Topic | Page |
| --- | --- | --- |
| 01 | Linux architecture, system calls and embedded Linux | 2 |
| 02 | File descriptors, permissions and flags | 3 |
| 03 | Opening, writing and closing files | 4 |
| 04 | Reading files and file offsets | 5 |
| 05 | Appending and buffering | 6 |
| 06 | File descriptor duplication | 7 |
| 07 | Output redirection with dup2 | 8 |
| 08 | System call tracing and dynamic loading | 9 |
| 09 | Actual trace results and statistics | 10 |
| 10 | Command reference and interview revision | 11 |
| 11 | Repository workflow and next steps | 12 |

### How to use this book

Read the theory, run the C examples in ~/linux_learning/day01, compare your results, then use the interview revision page. The Day 01 notes are cumulative; the next revision will add process management and subsequent topics.

Evidence note: terminal excerpts are from your shared results. Early exercise source listings are reconstructed equivalents where the exact earlier source was not supplied; all examples are learning code, not production-ready drivers. New runtime measurements and hypothetical outputs are not presented as your results.

## 01 Architecture and system calls

Concepts: program, operating system, kernel, user space, system calls, embedded Linux

### What is Linux?

Linux is the kernel: the privileged core that manages CPU scheduling, memory, devices, filesystems and networking. A Linux operating system distribution combines the kernel with userspace tools, libraries and applications. Ubuntu is the distribution you are learning on.

```text
User space    C program / shell / services
                    | libc / POSIX APIs
                    v
              System call interface
==================== privilege boundary ====================
Kernel space  scheduler | VFS | memory | networking
                         device drivers
                    |
                    v
Hardware       CPU | RAM | storage | UART | network
```

### System call versus library function

| Interface | What happens | Example |
| --- | --- | --- |
| System call | Controlled request for a kernel service. C wrappers expose many calls. | read, write, close |
| Library function | User-space implementation; may invoke zero or many system calls. | printf, strlen, fopen |
| Shell command | A command executed by the shell or an external program. | cat, ls, gcc |

For example, strlen counts characters in memory without needing a system call. printf formats data and can buffer it; when the stream is flushed, libc may invoke write. open on Ubuntu commonly uses openat underneath.

### Linux and embedded Linux

| General Linux system programming | Embedded Linux development |
| --- | --- |
| Processes, files, sockets, threads, memory and debugging. | Same APIs plus target hardware, bootloader, kernel configuration, root filesystem, device tree, drivers and cross-compilation. |
| Development on Ubuntu or another host. | Development on a host and deployment to a constrained target (e.g., QEMU or ARM board). |

NetGuard-RT already uses user-space Linux C APIs, libpcap, pthreads and serial I/O. Module 12 added a Buildroot/QEMU deployment; kernel and custom driver development are later milestones.

## 02 File descriptors and permissions

Concepts: descriptor table, standard streams, flags, octal permission bits

A file descriptor (FD) is a non-negative integer indexing a process descriptor table. It references a kernel open file description containing the current offset and file status flags. FDs also refer to pipes, sockets and many device files.

```text
Process FD table                Kernel open file descriptions
0  stdin   ------------------->  terminal input
1  stdout  ------------------->  terminal output
2  stderr  ------------------->  terminal error stream
3  fd      ------------------->  open data.txt + offset
```

### Actual terminal observation

```text
$ echo $$
2968
$ ls -l /proc/$$/fd
0   -> /dev/pts/0
1   -> /dev/pts/0
2   -> /dev/pts/0
255 -> /dev/pts/0
```

$$ expands to the shell PID. /proc exposes process information; /dev/pts/0 is a pseudoterminal. FD 255 is an extra Bash descriptor in this session, not a standard stream. The lowest unused FD was 3.

### Flags and permission bits

| Flag | Effect |
| --- | --- |
| O_RDONLY / O_WRONLY / O_RDWR | Open for read / write / both. |
| O_CREAT | Create if missing (requires mode argument). |
| O_TRUNC | Clear existing regular file when opened for writing. |
| O_APPEND | Write at the end of the file on each write. |
| O_CLOEXEC | Close descriptor on successful exec. |

Mode 0644: leading zero means octal; owner 6 = read + write, group 4 = read, others 4 = read. Bit values: r = 4, w = 2, x = 1. The actual creation mode is affected by umask (and possibly default ACLs); mode does not alter an existing file merely opened with O_CREAT.

```bash
ls -l data.txt
stat data.txt
umask
chmod 644 data.txt
```

Permissions apply to device nodes too: /dev/ttyACM0 may require membership in dialout on Ubuntu. Prefer proper group permissions over unnecessary root execution.

## 03 Opening, writing and closing files

Practical: file_demo.c | reference version of the earlier exercise

| API | Return value / role |
| --- | --- |
| open(path, flags, mode) | FD >= 0 on success, -1 on error. Mode is needed for O_CREAT. |
| write(fd, buf, count) | Number of bytes written, or -1 on error. May be shorter than requested. |
| close(fd) | Releases the FD; 0 on success, -1 on error. |
| perror(label) | Prints a description of errno for the failing operation. |

```c
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    const char *msg = "Learning Linux System Programming\n";
    int fd = open("data.txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    printf("File Descriptor: %d\n", fd);
    ssize_t n = write(fd, msg, strlen(msg));
    if (n == -1) {
        perror("write");
        close(fd);
        return 1;
    }
    if ((size_t)n != strlen(msg)) {
        fprintf(stderr, "Incomplete write\n");
        close(fd);
        return 1;
    }
    if (close(fd) == -1) {
        perror("close");
        return 1;
    }
    printf("Data written successfully\n");
    return 0;
}
```

### Compile and run

```bash
mkdir -p ~/linux_learning/day01
cd ~/linux_learning/day01
nano file_demo.c
gcc -Wall -Wextra file_demo.c -o file_demo
./file_demo
cat data.txt
```

### Actual output

```text
File Descriptor: 3
Data written successfully
Learning Linux System Programming
```

The message is 34 bytes including the newline. Re-running this example truncates data.txt, so run it before the append exercise. Production implementations should handle interrupted/partial writes with a loop; successful write does not guarantee durable storage.

## 04 Reading data and seeking

Practicals: read_demo.c and seek_demo.c | reconstructed reference versions

### read() and buffer termination

read returns the number of bytes read, 0 at end of file, or -1 on error. ssize_t is signed so it can represent -1. read does not append a C string terminator; reserve space and add it yourself when treating text as a string.

```c
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    int fd = open("data.txt", O_RDONLY);
    if (fd == -1) { perror("open"); return 1; }
    char buf[100];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n < 0) { perror("read"); close(fd); return 1; }
    buf[n] = '\0';
    printf("File Descriptor: %d\n", fd);
    printf("Bytes Read: %zd\n", n);
    printf("Data: %s", buf);
    close(fd);
    return 0;
}
```

### lseek() and offsets

lseek(fd, offset, whence) changes the current offset of a seekable open file; returns the new offset (off_t), or -1. SEEK_SET = absolute position, SEEK_CUR = relative to current offset, SEEK_END = relative to file end.

```c
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    int fd = open("data.txt", O_RDONLY);
    char buf[6] = {0};
    if (fd == -1) { perror("open"); return 1; }
    if (read(fd, buf, 5) != 5) { close(fd); return 1; }
    printf("First 5 bytes: %s\n", buf);
    off_t pos = lseek(fd, 0, SEEK_CUR);
    if (pos == (off_t)-1) { perror("lseek"); close(fd); return 1; }
    printf("Current offset: %lld\n", (long long)pos);
    if (lseek(fd, 9, SEEK_SET) == (off_t)-1 ||
        read(fd, buf, 5) != 5) { close(fd); return 1; }
    printf("Data at offset 9: %s\n", buf);
    close(fd);
    return 0;
}
```

```text
$ ./read_demo
File Descriptor: 3
Bytes Read: 34
Data: Learning Linux System Programming
$ ./seek_demo
First 5 bytes: Learn
Current offset: 5
Data at offset 9: Linux
```

Offsets start at 0. Reading five bytes advances the offset to 5. Pipes, sockets and typical UART devices are not seekable; lseek fails (ESPIPE).

## 05 Appending and buffered I/O

Practicals: append_demo.c and buffer_demo.c

### Append a security event without overwriting

```c
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
int main(void) {
    const char *msg = "New security event recorded\n";
    int fd = open("data.txt", O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (fd == -1) { perror("open"); return 1; }
    ssize_t n = write(fd, msg, strlen(msg));
    if (n == -1) { perror("write"); close(fd); return 1; }
    if ((size_t)n != strlen(msg)) { close(fd); return 1; }
    close(fd);
    puts("Data appended successfully");
    return 0;
}
```

```text
$ ./append_demo
$ ./append_demo
$ cat data.txt
Learning Linux System Programming
New security event recorded
New security event recorded
```

Observed file: 34 + 28 + 28 = 90 bytes. O_APPEND is useful in NetGuard-RT security logging. fopen(path, "a") provides the C stream equivalent.

### Buffered versus unbuffered interfaces

| Buffered C streams | Direct system call interface |
| --- | --- |
| printf, fprintf, fread, fwrite; user-space stream buffer can group operations. | read, write; no C stream buffering, but kernel/driver caching still exists. |
| fflush moves pending stream output toward the kernel. | fsync on a suitable file requests persistence; close alone does not guarantee durability. |

```c
#include <stdio.h>
#include <unistd.h>
int main(void) {
    printf("Buffered output...");
    sleep(3);
    fflush(stdout);
    sleep(3);
    printf("\n");
    fflush(stdout);
    write(STDOUT_FILENO, "Unbuffered output\n", 18);
    return 0;
}
```

```text
$ ./buffer_demo
Buffered output...
Unbuffered output
```

On a typical terminal, stdout is line buffered; an explicit flush shows the first message after about 3 s. User confirmed the text, not precise timing. A redirected stdout is commonly fully buffered.

## 06 File descriptor duplication

Practical: dup_demo.c

dup(oldfd) creates a new FD using the lowest currently unused number. Both FDs share the open file description, including its offset and file status flags; per-descriptor flags are separate. Closing one descriptor does not invalidate the other.

```text
FD 3 ---------+
              +-- Open file description -- dup_data.txt
FD 4 ---------+      (shared offset)
```

```c
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(void)
{
    int fd = open("dup_data.txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) { perror("open"); return 1; }
    int newfd = dup(fd);
    if (newfd == -1) {
        perror("dup");
        close(fd);
        return 1;
    }
    printf("Original FD: %d\n", fd);
    printf("Duplicate FD: %d\n", newfd);

    const char *msg1 = "Written using original FD\n";
    const char *msg2 = "Written using duplicate FD\n";
    write(fd, msg1, strlen(msg1));
    write(newfd, msg2, strlen(msg2));
    close(fd);
    close(newfd);
    return 0;
}
```

### Compile, execute and verify

```text
$ gcc -Wall -Wextra dup_demo.c -o dup_demo
$ ./dup_demo
Original FD: 3
Duplicate FD: 4
$ cat dup_data.txt
Written using original FD
Written using duplicate FD
```

The second write continues from the shared offset. No independent copy of the file is created. In production, check both write() return values and handle partial writes.

### Why this matters

Shell pipelines, output redirection, daemon logging and inter-process communication all rely on correct descriptor ownership. Duplicating a descriptor is different from opening the same path twice, which generally creates independent open file descriptions.

## 07 Redirection with dup2()

Practical: redirect_demo.c

dup2(oldfd,newfd) duplicates to a specified FD, closing an existing newfd atomically as part of the operation if necessary. If oldfd == newfd and the FD is valid, it returns unchanged. The successful return value is newfd.

```text
Before: stdout (FD 1) ----> terminal
After : stdout (FD 1) ----> output.txt
        fd 3 closed, FD 1 still valid
```

```c
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    printf("Before redirection\n");
    fflush(stdout);
    int fd = open("output.txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) { perror("open"); return 1; }
    if (dup2(fd, STDOUT_FILENO) == -1) {
        perror("dup2");
        close(fd);
        return 1;
    }
    if (fd != STDOUT_FILENO) close(fd);
    printf("This message is redirected to file\n");
    printf("Learning Linux System Programming\n");
    fflush(stdout);
    return 0;
}
```

### Actual output

```text
$ ./redirect_demo
Before redirection
$ cat output.txt
This message is redirected to file
Learning Linux System Programming
```

### Shell redirection reference

| Command | Meaning |
| --- | --- |
| ls > files.txt | Replace destination with stdout. |
| ls >> files.txt | Append stdout. |
| wc -l < data.txt | Read stdin from a file. |
| ls nonexistent 2> error.log | Redirect stderr. |
| ls > output.txt 2>&1 | Send stdout and stderr to the same file; order matters. |

Flush buffered stdout before changing its underlying FD. Separate terminal and trace output can interleave; use strace -o to keep a clean trace. NetGuard-RT used > ... 2>&1 to collect packet processing logs.

## 08 System call tracing and dynamic loading

Tool: strace 6.8 | verified installed on Ubuntu

strace traces system calls and signals. It helps identify missing files, failing device opens, descriptor use, networking operations and runtime behavior. It is not a complete C source-level debugger, and tracing can perturb timing.

```text
$ strace -V
strace -- version 6.8

$ strace -e trace=openat,read,write,close ./read_demo
openat(AT_FDCWD, "/etc/ld.so.cache", O_RDONLY|O_CLOEXEC) = 3
close(3) = 0
openat(AT_FDCWD, "/lib/x86_64-linux-gnu/libc.so.6",
       O_RDONLY|O_CLOEXEC) = 3
read(3, "\177ELF..."..., 832) = 832
close(3) = 0
openat(AT_FDCWD, "data.txt", O_RDONLY) = 3
read(3, "Learning Linux System Programmin"..., 99) = 90
write(1, "File Descriptor: 3\n", 19) = 19
write(1, "Bytes Read: 90\n", 15) = 15
write(1, "Data: Learning Linux System Prog"..., 96) = 96
close(3) = 0
+++ exited with 0 +++
```

Trace excerpts are shortened/reformatted for print; the syscall names, FD values, byte counts and exit result are from your actual output. Program stdout interleaving was removed for readability.

### What happened before main()?

| Observed item | Meaning |
| --- | --- |
| /etc/ld.so.cache | Dynamic linker cache for finding shared libraries. |
| libc.so.6 | GNU C library: standard C functions and system call wrappers. |
| ELF | Executable and Linkable Format for Linux binaries and shared libraries. |
| O_CLOEXEC | Close FD automatically on successful exec. |
| AT_FDCWD | Resolve relative path from current working directory. |

The dynamic loader opened libc and read its ELF header before your application accessed data.txt. FD 3 was reused after earlier closes. open() is a C API and commonly invokes openat on glibc/Linux. Native and target ELF binaries must match the target architecture and compatible runtime.

### NetGuard-RT connection

Use strace to investigate serial access failures, missing libraries after Buildroot deployment and log file creation. strace does not prove device-specific driver correctness or real-time guarantees.

## 09 Trace evidence and statistics

Actual measured results from the Day 01 exercises

### Duplication and redirection evidence

```text
$ strace -e trace=openat,dup,write,close ./dup_demo
openat(AT_FDCWD, "dup_data.txt", O_WRONLY|O_CREAT|O_TRUNC,
       0644) = 3
dup(3) = 4
write(3, "Written using original FD\n", 26) = 26
write(4, "Written using duplicate FD\n", 27) = 27
close(3) = 0
close(4) = 0
+++ exited with 0 +++

$ strace -e trace=openat,dup2,write,close ./redirect_demo
write(1, "Before redirection\n", 19) = 19
openat(AT_FDCWD, "output.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644) = 3
dup2(3, 1) = 1
close(3) = 0
write(1, "This message is redirected to fi"..., 35) = 35
write(1, "Learning Linux System Programmin"..., 34) = 34
+++ exited with 0 +++
```

### strace -c ./read_demo

39 total system calls; one reported failure in access. The application exited successfully in the detailed trace. All reported time values were 0.000000 s (too short for the shown measurement resolution, not literally free operations).

| System call | Calls | System call | Calls |
| --- | --- | --- | --- |
| read | 2 | write | 3 |
| close | 3 | fstat | 3 |
| mmap | 8 | mprotect | 3 |
| munmap | 1 | brk | 3 |
| pread64 | 2 | access (1 error) | 1 |
| execve | 1 | arch_prctl | 1 |
| set_tid_address | 1 | openat | 3 |
| set_robust_list | 1 | prlimit64 | 1 |
| getrandom | 1 | rseq | 1 |

An access failure can be a harmless optional-file check by the loader, but the exact path was not captured here. To inspect it, execute: strace -e trace=access ./read_demo.

mmap and munmap map/unmap memory, mprotect changes protections, brk adjusts the process data segment boundary; execve loads a new program image. We will study these in later days.

## 10 Commands and interview revision

Use this page as a quick-reference sheet before interviews

| Command | Purpose |
| --- | --- |
| mkdir -p ~/linux_learning/day01 | Create learning directory and parents. |
| cd ~/linux_learning/day01 | Enter day folder. |
| nano file_demo.c | Edit C source; Ctrl+O, Enter, Ctrl+X to save/exit. |
| gcc -Wall -Wextra file_demo.c -o file_demo | Compile with warnings, name executable. |
| ./file_demo / cat data.txt | Run executable / inspect the file. |
| echo $$ / ls -l /proc/$$/fd | Shell PID / inspect descriptor links. |
| ls -l / stat / umask / chmod | Inspect file metadata, creation mask and permissions. |
| strace -V / strace ./read_demo | Check version / trace calls. |
| strace -e trace=read,write ./read_demo | Filter trace by syscall. |
| strace -c ./read_demo | Summarize calls, errors and measured time. |
| strace -o trace.log ./read_demo | Write trace to a separate file. |
| strace -T ./read_demo | Display duration of individual system calls. |
| strace -f ./program / strace -p PID | Follow descendants / attach with appropriate permissions. |

### Ten interview questions

| Question | Short answer |
| --- | --- |
| What is a system call? | Controlled entry to the kernel to request an OS service. |
| Kernel vs user space? | Kernel has privileged access; applications run with restricted access. |
| Why is first FD usually 3? | Standard descriptors 0, 1, 2 are often already open. |
| read() returns 0? | End-of-file for a nonzero read on a regular file. |
| What if write is short? | Handle remaining bytes and EINTR in robust code. |
| O_APPEND vs O_TRUNC? | Append preserves content; truncation clears it on open. |
| printf vs write? | Formatted stream I/O vs descriptor-based byte I/O. |
| fflush vs fsync? | Flush user stream vs request filesystem persistence. |
| dup vs dup2? | Lowest free descriptor vs explicit destination. |
| Why use strace? | Observe kernel requests, failures and process activity. |

## 11 Repository workflow and next steps

Keep revision notes, source files and reproducible experiments together

### Recommended repository: Linux-Systems-Programming

```text
Linux-Systems-Programming/
|-- README.md
|-- .gitignore
|-- docs/
|   |-- Day01_File_IO.md
|   `-- Linux_System_Programming_Notes.pdf
|-- day01/
|   |-- file_demo.c
|   |-- read_demo.c
|   |-- seek_demo.c
|   |-- append_demo.c
|   |-- buffer_demo.c
|   |-- dup_demo.c
|   `-- redirect_demo.c
`-- day02/                 (future process exercises)
```

Keep the Linux-learning repo separate from NetGuard-RT. Commit source and concise Markdown; generated binary files, temporary traces and test outputs are ignored. PDF is optional in GitHub; keep a cumulative PDF in your saved files for printing. Never commit access tokens, environment secrets or private logs.

### Set up Git locally (Ubuntu)

```bash
cd ~/linux_learning
git init -b main
cat > .gitignore <<'EOF'
day*/file_demo
day*/read_demo
day*/seek_demo
day*/append_demo
day*/buffer_demo
day*/dup_demo
day*/redirect_demo
*.o
*.log
day*/*.txt
EOF
mkdir -p docs
git add .gitignore day01/*.c
git status --short
git commit -m "Add Day 1 Linux file IO and descriptor exercises"
```

Create an empty GitHub repository named Linux-Systems-Programming in your account, then connect it. Copy these notes into docs/ and add them in a separate commit, or include them in the first commit if already copied.

```bash
git remote add origin https://github.com/swapnali0409/Linux-Systems-Programming.git
git push -u origin main
```

Next: Day 02 process management, then threads and IPC, memory and sockets; follow with boot flow, Buildroot/Yocto, kernel modules and device drivers.
