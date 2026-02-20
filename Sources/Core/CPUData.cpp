#include "pch.hpp"
#include "Core/CPUData.hpp"

#ifdef _WIN32

#include <windows.h>
#include <vector>

void CPUData::Get()
{
    int CPUInfo[4] = { -1 };
    unsigned   nExIds, i = 0;
    char CPUBrandString[0x40] = { '\0' };
    // Get the information associated with each extended ID.
    __cpuid(CPUInfo, 0x80000000);
    nExIds = CPUInfo[0];
    for (i = 0x80000000; i <= nExIds; ++i)
    {
        __cpuid(CPUInfo, i);
        // Interpret CPU brand string
        if (i == 0x80000002)
            memcpy(CPUBrandString, CPUInfo, sizeof(CPUInfo));
        else if (i == 0x80000003)
            memcpy(CPUBrandString + 16, CPUInfo, sizeof(CPUInfo));
        else if (i == 0x80000004)
            memcpy(CPUBrandString + 32, CPUInfo, sizeof(CPUInfo));
    }

    name = CPUBrandString;
    for (int i = name.size() - 1; i > 0; i--)
    {
        if (name[i] != ' ')
        {
            name.resize(i + 1);
            break;
        }
    }

    DWORD len = 0;
    GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &len);

    std::vector<char> buffer(len);
    PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX info = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buffer.data());

    if (!GetLogicalProcessorInformationEx(RelationProcessorCore, info, &len))
        return;

    char* ptr = buffer.data();
    char* end = buffer.data() + len;

    while (ptr < end)
    {
        PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX p = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(ptr);
        if (p->Relationship == RelationProcessorCore)
        {
            physicalCores++;
            // Count logical processors for this core
            DWORD l = 0;
            for (DWORD i = 0; i < sizeof(ULONG_PTR) * 8; ++i)
            {
                if (p->Processor.GroupMask[0].Mask & (1ULL << i))
                    logicalCores++;
            }
        }
        ptr += p->Size;
    }

    // Get number of physical sockets
    len = 0;
    GetLogicalProcessorInformationEx(RelationProcessorPackage, nullptr, &len);
    std::vector<char> buffer2(len);
    PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX pkgInfo = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buffer2.data());
    if (GetLogicalProcessorInformationEx(RelationProcessorPackage, pkgInfo, &len))
    {
        int socketCount = 0;
        char* ptr2 = buffer2.data();
        char* end2 = buffer2.data() + len;
        while (ptr2 < end2)
        {
            PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX p = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(ptr2);
            if (p->Relationship == RelationProcessorPackage)
                socketCount++;
            ptr2 += p->Size;
        }
        sockets = socketCount;
    }

    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
        "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {

        DWORD mhz = 0;
        DWORD size = sizeof(DWORD);
        RegQueryValueExA(hKey, "~MHz", nullptr, nullptr, reinterpret_cast<BYTE*>(&mhz), &size);
        RegCloseKey(hKey);

        baseFrequency = mhz;
    }

}

#else
#include <fstream>
#include <set>
#include <utility>

void CPUData::Get()
{
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line;
    std::set<int> physicalIds;
    std::set<std::pair<int, int>> coreIds; // (physical_id, core_id)
    uint64_t logicalCount = 0;
    float baseFreq = 0.0f;

    while (std::getline(cpuinfo, line))
    {
        if (line.find("model name") == 0 && name.empty())
        {
            auto pos = line.find(":");
            if (pos != std::string::npos)
                name = line.substr(pos + 2); // skip ": "
        }

        if (line.find("physical id") == 0)
        {
            int pid = std::stoi(line.substr(line.find(":") + 1));
            physicalIds.insert(pid);
        }

        if (line.find("core id") == 0)
        {
            int core_id = std::stoi(line.substr(line.find(":") + 1));
            int physical_id = -1;

            // look back for the last physical_id
            std::ifstream cpuinfo2("/proc/cpuinfo");
            std::string l2;
            int lastPhysical = -1;
            while (std::getline(cpuinfo2, l2))
            {
                if (l2.find("physical id") == 0)
                    lastPhysical = std::stoi(l2.substr(l2.find(":") + 1));
                if (l2.find("core id") == 0)
                {
                    int c = std::stoi(l2.substr(l2.find(":") + 1));
                    if (c == core_id) { physical_id = lastPhysical; break; }
                }
            }

            if (physical_id != -1)
                coreIds.insert({ physical_id, core_id });
        }

        if (line.find("cpu MHz") == 0)
        {
            float freq = std::stof(line.substr(line.find(":") + 1));
            if (baseFrequency == 0.0f) // take first entry
                baseFrequency = freq;
        }

        if (line.empty())
            logicalCores++;
    }

    sockets = physicalIds.empty() ? 1 : physicalIds.size();
    physicalCores = coreIds.empty() ? logicalCount : coreIds.size();
}
#endif