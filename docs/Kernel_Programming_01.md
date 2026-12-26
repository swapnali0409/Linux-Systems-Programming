# Kernel Programming and Device Drivers - Learning Notes

## 01 Kernel programming and device drivers

26 December 2026 | NetGuard-RT Module 14 | Practical learning sequence

**Purpose:** Extend NetGuard-RT with a custom Linux character device for exchanging security-event records. Learn the kernel interface in an Ubuntu virtual machine before integrating it into the project.

### What are we learning?

| Topic | Meaning and use |
| --- | --- |
| Linux system programming | User-space C programs use system calls for files, devices, processes and communication. |
| Kernel programming | Code runs inside the privileged Linux kernel; mistakes can affect the entire OS. |
| Device driver | Kernel code exposing an interface for hardware or a virtual device. Our example is a software-only character device. |
| Embedded Linux | Linux deployed on a dedicated target. The same APIs apply where the kernel and configuration support them. |

### System architecture

```text
USER SPACE
NetGuard-RT IDS --> log_alert() --> kernel_event_publish()
                             |                   |
                       logs / UART          open / write / close
---------------------------------------------------------------
KERNEL SPACE                            /dev/netguard_events
                                                 |
                                           miscdevice / fops
                                                 |
                                           mutex + FIFO
---------------------------------------------------------------
USER SPACE              reader <-- read() <-- queued events
```

### Verified development environment

| Parameter | Observed value |
| --- | --- |
| Platform | Ubuntu 24.04 LTS in VirtualBox, x86-64 |
| Running kernel | 6.17.0-20-generic |
| Compiler / make | GCC 13.3.0 / GNU Make 4.3 |
| Kernel headers | /lib/modules/$(uname -r)/build |
| Resources | 4.0 GB disk available; 1.3 GiB RAM available before labs |

Kernel modules were built, loaded and tested on the Ubuntu VM, not on the Buildroot QEMU image or an industrial device. Driver and user-space software use separate privilege domains.

## 02 Loadable kernel modules

14.1-14.4 | Environment, lifecycle, logging and parameters

### Core terms

A loadable kernel module (LKM) adds functionality at runtime without rebuilding or rebooting the kernel. A .ko file is a kernel module, not a normal user-space executable. module_init() registers the initialization callback; module_exit() registers cleanup.

```c
#include <linux/module.h>
#include <linux/init.h>

static int __init netguard_init(void)
{
    pr_info("NetGuard-RT: Kernel module loaded\n");
    return 0;
}
static void __exit netguard_exit(void)
{
    pr_info("NetGuard-RT: Kernel module removed\n");
}
module_init(netguard_init);
module_exit(netguard_exit);
MODULE_LICENSE("GPL");
```

Example lifecycle excerpt. The actual learning source also includes module metadata. Return 0 on success or a negative kernel error code when initialization fails.

### Build, inspect, load, unload

```bash
uname -r
uname -m
ls -ld /lib/modules/$(uname -r)/build
printf 'obj-m := netguard_hello.o\n' > Makefile
make -C /lib/modules/$(uname -r)/build M="$PWD" modules
modinfo ./netguard_hello.ko
sudo insmod ./netguard_hello.ko
lsmod | grep netguard_hello
sudo dmesg | grep 'NetGuard-RT' | tail -n 5
sudo rmmod netguard_hello
```

| Command / concept | Purpose |
| --- | --- |
| obj-m | Kbuild target for an external module. |
| make -C ... M=... modules | Use the running kernel headers to build module source in the current folder. |
| modinfo / vermagic | Inspect metadata and kernel compatibility information. |
| insmod / rmmod | Insert / remove the named kernel module. |
| lsmod / dmesg | List loaded modules / inspect kernel messages. |

Observed: netguard_hello.ko = 174K; kernel log showed successful load and removal. Compiler package revision warning (same GCC 13.3.0) and skipped optional BTF generation did not prevent the tested modules from working. Do not generalize this to arbitrary mismatched kernels.

## 03 Module parameters and read-only devices

14.4-14.5 | Sysfs, miscdevice, file operations

### Module parameters

```c
static unsigned int alert_threshold = 10;
module_param(alert_threshold, uint, 0444);
MODULE_PARM_DESC(alert_threshold, "Alert threshold");
```

module_param exposes a configuration value when inserting a module and, with permission bits, in sysfs. The parameter exercise validated the range 1-1000 at initialization; 0444 makes the sysfs attribute read-only. It did not change the actual NetGuard-RT IDS threshold.

```bash
sudo insmod ./netguard_params.ko alert_threshold=20
cat /sys/module/netguard_params/parameters/alert_threshold
20
sudo rmmod netguard_params
```

### Character device basics

A character device provides a file-descriptor interface, generally for byte streams or records. A miscdevice is a convenient way to register a simple character device with the Linux misc subsystem. A hardware peripheral is not required.

```c
static const struct file_operations netguard_fops = {
    .owner = THIS_MODULE,
    .read = netguard_read,
};
static struct miscdevice netguard_device = {
    .minor = MISC_DYNAMIC_MINOR,
    .name = "netguard_status",
    .fops = &netguard_fops,
    .mode = 0444,
};
```

| Identifier | Purpose |
| --- | --- |
| misc_register() / misc_deregister() | Create and remove the device registration. |
| file_operations | Connect requested operations to kernel callbacks. |
| THIS_MODULE | Module ownership reference protects code during file use. |
| simple_read_from_buffer() | Copy bounded data and maintain file position for reads. |
| Major / minor | Identify a device registration; dynamic minor can change between runs. |

### Observed device output

```text
$ ls -l /dev/netguard_status
cr--r--r-- 1 root root 10, 263 ... /dev/netguard_status
$ cat /sys/class/misc/netguard_status/dev
10:263
$ cat /dev/netguard_status
NetGuard-RT: Kernel driver operational
```

The driver was successfully registered and removed. The major/minor values above are observed values, not hard-coded identifiers.

## 04 User-space and kernel-space communication

14.6 | File descriptors, safe copying and read/write driver

### Use ordinary Linux system calls

```c
int fd = open("/dev/netguard_status", O_RDONLY);
if (fd < 0) { perror("open"); return 1; }
/* Read within buffer limits and handle errors. */
ssize_t n = read(fd, buffer, sizeof(buffer) - 1);
close(fd);
```

The read-only user application returned descriptor 3 and 39 bytes. strace verified the exact kernel requests; open() appeared as openat() through libc.

```text
openat(AT_FDCWD, "/dev/netguard_status", O_RDONLY) = 3
read(3, "NetGuard-RT: Kernel driver opera"..., 99) = 39
close(3) = 0
+++ exited with 0 +++
```

### How user memory is accessed

| API | Meaning |
| --- | --- |
| copy_from_user() | Copy bytes from user memory into a kernel buffer. A nonzero return means bytes were not copied. |
| copy_to_user() | Copy bytes from the kernel to a user buffer. Check for a nonzero return. |
| -EFAULT | Report failed user-memory transfer. Never directly dereference an untrusted user pointer. |
| loff_t *offset | File-position argument; a regular read-only status device uses it to report EOF after data is read. |

### Read/write device experiment

The second driver stored only the latest event in a 128-byte buffer. It used a mutex, explicit lengths and a root-only 0600 device mode. This is a virtual message device, not a real hardware driver.

```text
$ sudo cat /dev/netguard_message
No security event recorded
$ printf 'TEST EVENT: Suspicious TCP activity\n' |
  sudo tee /dev/netguard_message > /dev/null
$ sudo cat /dev/netguard_message
TEST EVENT: Suspicious TCP activity
# Actual kernel log:
NetGuard-RT: Event received (36 bytes)
```

The experiment demonstrates communication in both directions. The latest-message implementation overwrites earlier records, motivating a FIFO for multiple events.

## 05 Kernel FIFO and synchronization

14.7 | Circular buffer; eight records; 128-byte payload each

A FIFO returns records in first-in, first-out order. Our bounded queue has eight slots, each with a 128-byte payload and a length field. Maximum payload capacity is 1024 bytes; metadata and mutex memory are additional.

```c
struct security_event {
    char data[128];
    size_t length;
};
static struct security_event queue[8];
static unsigned int head, tail, queued;
static DEFINE_MUTEX(queue_lock);
```

### Circular buffer algorithm

```text
Write: validate count; copy input from user
       lock mutex; reject if queued == 8
       store at queue[tail]; tail = (tail + 1) % 8
       queued++; unlock; return count

Read:  lock mutex; return 0 if queued == 0
       reject if caller buffer is smaller than record
       copy queue[head] to user
       head = (head + 1) % 8; queued--; unlock
       return record length
```

| Concept | Why it matters |
| --- | --- |
| head / tail / queued | Read index, next write index, number of occupied slots. |
| Modulo (%) | Wraps indices back to zero, reusing removed slots. |
| mutex_lock() / mutex_unlock() | Serialize accesses from concurrent user-space processes. Mutex may sleep; not for hard interrupt context. |
| Bounded queue | Reject new record when full rather than overwrite existing records. |
| Empty queue | This exercise returns 0 (EOF) immediately, not a waiting read. cat drains the queue then exits. |

### Actual FIFO test

```text
$ sudo cat /dev/netguard_events
Event 1: Suspicious TCP flags
Event 2: ICMP flood detected
Event 3: Modbus policy violation
$ sudo cat /dev/netguard_events
# No output: all three records were consumed.
```

Only synthetic records were used. Device mode 0600 restricts access to root by default. This in-memory FIFO is volatile, and restarting/unloading the driver clears its state.

## 06 Integrating the application and driver

14.8 | Separate kernel module and optional user-space bridge

### Changed project files

| Path | Purpose |
| --- | --- |
| linux_engine/include/kernel_event.h | Declare kernel_event_publish(alert_type, src_ip). |
| linux_engine/src/kernel_event.c | Optional, bounded formatting and one write per event. |
| linux_engine/src/logger.c | Forward log_alert() notifications to the driver after UART notification and file log. |
| linux_engine/tests/kernel_integration_test.c | Synthetic TCP-rule test with mock STM32 notification. |
| kernel_module/netguard_fifo.c + Makefile | Standalone kernel module source and build target. |

### Key code path

```c
void log_alert(const char *alert_type, const char *src_ip)
{
    notify_stm32(alert_type, src_ip);
    log_event(SECURITY_ALERT_LOG, "ALERT",
              alert_type, "Source", src_ip);
    kernel_event_publish(alert_type, src_ip);
}
```

The bridge checks NETGUARD_KERNEL_EVENTS=1. By default, publication is disabled. When enabled, snprintf formats a record, open(O_WRONLY | O_CLOEXEC) opens the device, write() sends it (retry only on EINTR), then close() releases the descriptor. Overlong formatted messages and incomplete writes are reported. It does not attempt to resend a partial record.

### Observed end-to-end result

```text
===== KERNEL INTEGRATION TEST =====
[ALERT] Suspicious SYN + FIN
[MOCK UART] Suspicious SYN+FIN | 198.51.100.10
[KERNEL] Security event queued
[IPS] Simulated block: 198.51.100.10
===== TEST COMPLETED =====
$ sudo cat /dev/netguard_events
[ALERT] Suspicious SYN+FIN | Source: 198.51.100.10
```

The security and prevention log files both contained records at 13:25:09 on 26 Dec 2026. The application built without reported warnings in that incremental build; the copied kernel source independently built into a 347K module (with the known compiler/BTF warnings).

Detection still occurs in user space. STM32 used a mock in this test, and blocking was simulated; the test does not establish physical UART or actual firewall enforcement for this new integration.

## 07 Reliability and limitations

14.9 | Verification checklist and honest engineering comparison

| Test | Status from supplied evidence |
| --- | --- |
| LKM load and removal | PASS: hello and parameter modules. |
| Read-only and read/write drivers | PASS: device output and dmesg. |
| FIFO order and drain | PASS: 3 records in order; subsequent read empty. |
| IDS-to-kernel + logs | PASS: synthetic TCP event, mock UART, simulated IPS. |
| Copied module builds | PASS: netguard_fifo.ko, 347K. |
| Disable integration / driver unavailable | PENDING: test instructions given; results not supplied. |
| Queue full / oversized record | PENDING: test instructions given; results not supplied. |
| Concurrency stress / latency / actual field deployment | NOT TESTED. |

### Failure handling and expected boundary behavior

| Condition | Expected behavior (not yet verified) |
| --- | --- |
| More than eight queued events | -ENOSPC; existing records remain. |
| Input exceeds 128 bytes | -EMSGSIZE; no record stored. |
| Read buffer too small | -EMSGSIZE; record retained. |
| Missing device or permission denied | open() fails; bridge reports failure; logger continues. |

### Comparison: Why implement a character driver?

| Alternative | Trade-off |
| --- | --- |
| Plain user-space log | Simpler, persistent file if managed appropriately. No custom driver necessary. |
| Linux kernel kfifo API | Reusable kernel FIFO implementation; preferable to hand-rolled buffering in many production designs. Our educational implementation explicitly shows indices and synchronization. |
| NetGuard-RT custom FIFO | Demonstrates kernel/user-space record exchange. Root-only, finite, volatile, no wait/poll notifications, no measured speed advantage. |

A custom driver is not automatically faster or safer than user-space IPC. Production deployment requires a justified need, review, input/security tests, explicit ownership and access policy, overflow accounting, monitoring and a reader lifecycle. No hard real-time guarantees or industrial certification are claimed.

Possible application: a controlled monitoring or diagnostic tool consuming event records from a local kernel interface; this is a lab prototype, not a production industrial security product.

## 08 Command reference and interview revision

Use these pages together with the exact C source committed to the learning repository.

| Command | Use |
| --- | --- |
| uname -r / uname -m | Running kernel release / machine architecture. |
| lsmod / modinfo module | Inspect module list or metadata. |
| make -C /lib/modules/$(uname -r)/build M="$PWD" modules | Build an out-of-tree module. |
| sudo insmod ./netguard_fifo.ko | Load only your compiled lab module. |
| sudo rmmod netguard_fifo | Remove your module after closing readers. |
| sudo dmesg \| tail -n 20 | Review recent kernel messages. |
| ls -l /dev/netguard_events | Check node type, permissions and major/minor. |
| sudo cat /dev/netguard_events | Consume all queued records, then exit when empty. |
| strace -e trace=openat,read,close ./user_app | Trace actual device communication. |
| sudo env NETGUARD_KERNEL_EVENTS=1 ... | Enable optional publication in the controlled root-only lab test. |

### Interview questions

| Question | Short answer |
| --- | --- |
| Why kernel programming? | To implement and understand kernel services and drivers. |
| Why a character device? | It gives a simple file-based API to exchange records. |
| Why mutex? | Protect shared queue metadata and record data from concurrent access. |
| What is copy_from_user()? | Checked transfer from user memory into kernel memory. |
| What if queue is full? | Reject the new record, report ENOSPC, preserve existing records (expected, pending boundary test). |
| Is the IDS now kernel-based? | No. The IDS remains in user space; the kernel driver stores event records. |
| Why not only use logs? | Logs are simpler and more persistent. The driver is an educational extension showing the interface and synchronization. |

### Next learning steps

Return to Linux system programming process management (fork, exec, wait), then IPC, threads, memory and sockets. Continue deeper kernel study with wait queues, poll, interrupts, platform drivers and Device Tree. Review whether kernel-level integration has a practical application before expanding its scope.

Repository practice: commit authored .c/.h/Makefile and Markdown, ignore .ko, .mod.c, .o, .cmd, Module.symvers, modules.order and executables. Store the learning exercises separately from the integrated NetGuard-RT driver.
