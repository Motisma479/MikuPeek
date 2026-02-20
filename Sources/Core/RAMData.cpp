#include "pch.hpp"
#include "Core/RAMData.hpp"

#ifdef _WIN32

#include <Windows.h>

void RAMData::Get()
{
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);
    GlobalMemoryStatusEx(&mem);

    total = mem.ullTotalPhys;
    available = mem.ullAvailPhys;
}

#else

#include <fstream>
#include <sstream>
void RAMData::Get()
{
    std::ifstream meminfo("/proc/meminfo");
    std::string line;

    while (std::getline(meminfo, line))
    {
        std::istringstream iss(line);
        std::string key;
        uint64_t value;
        std::string unit;

        iss >> key >> value >> unit;

        if (key == "MemTotal:")
            total = value * 1024; // kB to B
        else if (key == "MemAvailable:")
            available = value * 1024; // kB to B

        if (total && available)
            break; // found both, no need to continue
    }
}

#endif