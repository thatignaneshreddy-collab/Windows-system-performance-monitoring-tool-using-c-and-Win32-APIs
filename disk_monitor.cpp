#include <windows.h>

double getDiskUsage() {
    ULARGE_INTEGER freeBytes, totalBytes, freeBytesAvail;

    GetDiskFreeSpaceExA(
        "C:\\",
        &freeBytesAvail,
        &totalBytes,
        &freeBytes
    );

    return (double)(totalBytes.QuadPart - freeBytes.QuadPart)
           / totalBytes.QuadPart * 100.0;
}
