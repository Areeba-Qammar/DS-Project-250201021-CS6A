#ifndef MEMORY_USAGE_H
#define MEMORY_USAGE_H

// Asks the operating system for the highest RAM this program has used so far.
// Include this file BEFORE any file that has "using namespace std".

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>

inline double getPeakRamMB() {
    PROCESS_MEMORY_COUNTERS info;
    K32GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info));
    return info.PeakWorkingSetSize / (1024.0 * 1024.0);
}

#else // Linux
#include <sys/resource.h>

inline double getPeakRamMB() {
    struct rusage info;
    getrusage(RUSAGE_SELF, &info);
    return info.ru_maxrss / 1024.0;
}
#endif

#endif