#include <windows.h>

double getMemoryUsage() {
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);
    GlobalMemoryStatusEx(&mem);

    return (double)(mem.ullTotalPhys - mem.ullAvailPhys)
           / mem.ullTotalPhys * 100.0;
}
