/*
 * Linux System Information Viewer
 * A simple tool to display CPU, memory, and disk information
 * 
 * Compile: gcc sysinfo.c -o sysinfo
 * Run: ./sysinfo
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>

/* Get CPU information from /proc/cpuinfo */
void print_cpu_info() {
    FILE *fp = fopen("/proc/cpuinfo", "r");
    if (fp == NULL) {
        perror("Failed to open /proc/cpuinfo");
        return;
    }

    char line[256];
    char model_name[256] = "Unknown";
    int cores = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "model name") != NULL) {
            sscanf(line, "%*s %*s %*s %[^\n]", model_name);
        }
        if (strstr(line, "processor") != NULL) {
            cores++;
        }
    }
    fclose(fp);

    printf("=== CPU Information ===\n");
    printf("Model: %s\n", model_name);
    printf("Processor Count: %d\n\n", cores > 0 ? cores : 1);
}

/* Get memory information from sysinfo */
void print_memory_info() {
    struct sysinfo info;
    if (sysinfo(&info) != 0) {
        perror("Failed to get system info");
        return;
    }

    printf("=== Memory Information ===\n");
    printf("Total RAM: %lu MB\n", info.totalram / 1024 / 1024);
    printf("Free RAM:  %lu MB\n", info.freeram / 1024 / 1024);
    printf("Used RAM:  %lu MB\n", (info.totalram - info.freeram) / 1024 / 1024);
    printf("Memory Usage: %lu%%\n\n", 
           (info.totalram - info.freeram) * 100 / info.totalram);
}

/* Get disk information from df */
void print_disk_info() {
    printf("=== Disk Information ===\n");
    system("df -h | grep -E '^/dev/'");
    printf("\n");
}

/* Get system uptime */
void print_uptime() {
    struct sysinfo info;
    if (sysinfo(&info) != 0) {
        perror("Failed to get system info");
        return;
    }

    long days = info.uptime / 86400;
    long hours = (info.uptime % 86400) / 3600;
    long mins = (info.uptime % 3600) / 60;

    printf("=== System Uptime ===\n");
    printf("System has been running for %ld days, %ld hours, %ld minutes\n\n", 
           days, hours, mins);
}

/* Get kernel version via uname */
void print_kernel_info() {
    struct utsname uts;
    if (uname(&uts) != 0) {
        perror("Failed to get uname info");
        return;
    }

    printf("=== System Information ===\n");
    printf("Hostname: %s\n", uts.nodename);
    printf("Kernel: %s\n", uts.release);
    printf("Architecture: %s\n", uts.machine);
}

int main() {
    printf("\n");
    printf("######################################\n");
    printf("#     Linux System Information      #\n");
    printf("######################################\n\n");

    print_kernel_info();
    print_uptime();
    print_cpu_info();
    print_memory_info();
    print_disk_info();

    return 0;
}
