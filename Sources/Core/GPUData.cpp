#include "pch.hpp"
#include "Core/GPUData.hpp"

#ifdef _WIN32

#include <dxgi1_6.h>
#pragma comment(lib, "dxgi.lib")
#include <wrl/client.h>
#include <intrin.h>
std::vector<GPUData> GPUData::GetAll()
{
    std::vector<GPUData> gpus;

    Microsoft::WRL::ComPtr<IDXGIFactory6> factory;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory))))
        return gpus;

    auto WideToUTF8 = [](const wchar_t* wstr)
    {
        if (!wstr) return std::string();
        int size = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
        std::string result(size - 1, 0);
        WideCharToMultiByte(CP_UTF8, 0, wstr, -1, result.data(), size, nullptr, nullptr);
        return result;
    };

    for (UINT i = 0;; ++i)
    {
        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter;
        if (factory->EnumAdapters1(i, &adapter) == DXGI_ERROR_NOT_FOUND)
            break;

        DXGI_ADAPTER_DESC1 desc;
        adapter->GetDesc1(&desc);

        // Skip software adapter (WARP)
        if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
            continue;

        GPUData gpu;
        gpu.name = WideToUTF8(desc.Description);
        gpu.dedicatedVRAM = desc.DedicatedVideoMemory;
        gpu.sharedVRAM = desc.SharedSystemMemory;

        gpus.push_back(gpu);
    }

    return gpus;
}

#else

#include <filesystem>
#include <sstream>
std::vector<GPUData> GPUData::GetAll()
{
    std::vector<GPUData> gpus;

    const std::filesystem::path drmPath = "/sys/class/drm";

    if (!std::filesystem::exists(drmPath))
        return gpus;


    for (const auto& entry : std::filesystem::directory_iterator(drmPath))
    {
        if (!entry.is_directory())
            continue;

        const std::string name = entry.path().filename().string();
        if (name.find("card") != 0) // only card*
            continue;

        std::filesystem::path devicePath = entry.path() / "device";
        if (!std::filesystem::exists(devicePath))
            continue;

        GPUData gpu;

        // Read vendor/device
        std::ifstream vendorFile(devicePath / "vendor");
        std::ifstream deviceFile(devicePath / "device");

        if (vendorFile && deviceFile)
        {
            std::string vendorStr, deviceStr;
            vendorFile >> vendorStr;
            deviceFile >> deviceStr;
            gpu.name = "Vendor: " + vendorStr + " Device: " + deviceStr;
        }

        // Try AMD-style VRAM info
        std::ifstream vramFile(devicePath / "mem_info_vram_total");
        if (vramFile)
        {
            uint64_t vram = 0;
            vramFile >> vram;
            gpu.dedicatedVRAM = vram; // already bytes
        }
        else
        {
            std::ifstream barFile(devicePath / "resource");
            if (barFile)
            {
                std::string line;
                if (std::getline(barFile, line))
                {
                    std::istringstream iss(line);
                    uint64_t start, end;
                    iss >> std::hex >> start >> end;
                    gpu.dedicatedVRAM = end - start + 1;
                }
            }
        }

        std::ifstream meminfo("/proc/meminfo");
        std::string memLine;
        while (std::getline(meminfo, memLine))
        {
            if (memLine.find("MemAvailable:") == 0)
            {
                std::istringstream iss(memLine.substr(memLine.find(":") + 1));
                uint64_t availableKB;
                iss >> availableKB;
                gpu.sharedVRAM = availableKB * 1024;
                break;
            }
        }

        gpus.push_back(gpu);
    }

    return gpus;
}

#endif