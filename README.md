# Linux System Information Viewer

A simple C program to display system information on Linux, including CPU, memory, disk, and kernel details.

## Features

- **CPU Information**: Model name and processor count
- **Memory Information**: Total, free, used RAM and usage percentage
- **Disk Information**: Mounted partitions with usage stats
- **System Uptime**: How long the system has been running
- **Kernel Info**: Hostname, kernel version, and architecture

## Build

```bash
gcc sysinfo.c -o sysinfo
```

## Run

```bash
./sysinfo
```

## Sample Output

```
######################################
#     Linux System Information      #
######################################

=== System Information ===
Hostname: my-computer
Kernel: 5.15.0-generic
Architecture: x86_64

=== System Uptime ===
System has been running for 5 days, 2 hours, 30 minutes

=== CPU Information ===
Model: Intel(R) Core(TM) i7-9700K CPU @ 3.60GHz
Processor Count: 8

=== Memory Information ===
Total RAM: 32000 MB
Free RAM:  12000 MB
Used RAM:  20000 MB
Memory Usage: 62%

=== Disk Information ===
/dev/sda1      100G   50G   50G   50% /
/dev/sdb1      500G  200G  300G   40% /home
```

## Learning Topics

This project demonstrates:
- Linux system calls (`sysinfo`, `uname`)
- Reading procfs files (`/proc/cpuinfo`)
- Calling shell commands from C (`system()`)
- Basic file I/O in C

## License

MIT License
