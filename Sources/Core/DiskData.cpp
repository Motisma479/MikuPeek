#include "pch.hpp"
#include "Core/DiskData.hpp"

#ifdef _WIN32

#include "Windows.h"
void DiskData::Get()
{
    ULARGE_INTEGER freeBytesAvailable, totalBytes, freeBytes;

    if (GetDiskFreeSpaceExA("C:\\",
        &freeBytesAvailable,
        &totalBytes,
        &freeBytes))
    {
        total = totalBytes.QuadPart;
        available = freeBytes.QuadPart;
    }
}

#else

#include <sys/statvfs.h>
void DiskData::Get()
{
    struct statvfs stat;
    std::string path = "/";

    if (statvfs(path.c_str(), &stat) != 0)
    {
        // error reading filesystem
        return;
    }

    total = stat.f_blocks * stat.f_frsize;
    available = stat.f_bavail * stat.f_frsize;
}
#endif