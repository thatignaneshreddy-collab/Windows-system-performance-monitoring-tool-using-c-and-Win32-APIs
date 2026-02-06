#include <windows.h>
#include <pdh.h>
#include <pdhmsg.h>

#pragma comment(lib, "pdh.lib")

double getCPUUsage() {
    static PDH_HQUERY query;
    static PDH_HCOUNTER counter;
    static bool initialized = false;

    if (!initialized) {
        PdhOpenQueryA(NULL, 0, &query);
        PdhAddEnglishCounterA(
            query,
            "\\Processor(_Total)\\% Processor Time",
            0,
            &counter
        );
        PdhCollectQueryData(query);
        initialized = true;
        Sleep(100);
    }

    PdhCollectQueryData(query);

    PDH_FMT_COUNTERVALUE value;
    PdhGetFormattedCounterValue(
        counter,
        PDH_FMT_DOUBLE,
        NULL,
        &value
    );

    return value.doubleValue;
}
