#include <iostream>
#include <thread>
#include <mutex>
#include <windows.h>

#include "cpu_monitor.h"
#include "memory_monitor.h"
#include "disk_monitor.h"

// --------------------
// Shared Metrics Data
// --------------------
struct Metrics {
    double cpu = 0.0;
    double memory = 0.0;
    double disk = 0.0;
};

Metrics metrics;
std::mutex dataMutex;

// --------------------
// Collector Threads
// --------------------
void cpuThread() {
    while (true) {
        double cpu = getCPUUsage();
        {
            std::lock_guard<std::mutex> lock(dataMutex);
            metrics.cpu = cpu;
        }
        Sleep(1000);
    }
}

void memoryThread() {
    while (true) {
        double mem = getMemoryUsage();
        {
            std::lock_guard<std::mutex> lock(dataMutex);
            metrics.memory = mem;
        }
        Sleep(1000);
    }
}

void diskThread() {
    while (true) {
        double disk = getDiskUsage();
        {
            std::lock_guard<std::mutex> lock(dataMutex);
            metrics.disk = disk;
        }
        Sleep(1000);
    }
}

// --------------------
// Printer Thread
// --------------------
void printerThread() {
    while (true) {
        {
            std::lock_guard<std::mutex> lock(dataMutex);
            std::cout
                << "CPU: " << metrics.cpu << "% | "
                << "Memory: " << metrics.memory << "% | "
                << "Disk: " << metrics.disk << "%";

            // Bottleneck warnings
            if (metrics.cpu > 85)
                std::cout << "  CPU Bottleneck";
            if (metrics.memory > 80)
                std::cout << "  Memory Pressure";
            if (metrics.disk > 90)
                std::cout << "  Disk Saturation";

            std::cout << std::endl;
        }
        Sleep(1000);
    }
}

// --------------------
// Main Function
// --------------------
int main() {
    std::cout << "System Performance Monitoring Tool (Windows)\n";
    std::cout << "Press Ctrl + C to exit\n\n";

    std::thread t1(cpuThread);
    std::thread t2(memoryThread);
    std::thread t3(diskThread);
    std::thread t4(printerThread);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    return 0;
}
