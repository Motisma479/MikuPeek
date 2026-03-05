#include "pch.hpp"
#include "Core/NetworkData.hpp"

#ifdef _WIN32
#include <netioapi.h>
#include <iphlpapi.h>
#include <WS2tcpip.h>
#include <wlanapi.h>
#pragma comment(lib, "wlanapi.lib")
#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "Ws2_32.lib")

NET_IFINDEX GetActiveInterfaceIndex() {
    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    inet_pton(AF_INET, "8.8.8.8", &dest.sin_addr); // any public IP works

    NET_IFINDEX index = 0;
    if (GetBestInterfaceEx((sockaddr*)&dest, &index) == NO_ERROR) {
        return index;
    }
    return 0;
}

void NetworkData::Get()
{
    auto WideToUTF8 = [](const wchar_t* wstr)
        {
            if (!wstr) return std::string();
            int size = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
            std::string result(size - 1, 0);
            WideCharToMultiByte(CP_UTF8, 0, wstr, -1, result.data(), size, nullptr, nullptr);
            return result;
        };


    NET_IFINDEX activeIndex = GetActiveInterfaceIndex();
    if (activeIndex == 0) return;


    //use that to get flow information (not yet implemented)
    //PMIB_IF_TABLE2 table;
    //GetIfTable2(&table);
    //for (ULONG i = 0; i < table->NumEntries; i++) {
    //    auto& row = table->Table[i];
    //    if (row.InterfaceIndex != activeIndex) continue;
    //    //data since boot time
    //    std::wcout << row.Alias
    //        << L" RX=" << row.InOctets
    //        << L" TX=" << row.OutOctets << std::endl;

    //    //data limit
    //    row.ReceiveLinkSpeed;
    //    row.TransmitLinkSpeed;
    //}
    //FreeMibTable(table);


    ULONG size = 0;
    ULONG flags = GAA_FLAG_INCLUDE_PREFIX | GAA_FLAG_INCLUDE_GATEWAYS | GAA_FLAG_INCLUDE_ALL_INTERFACES | GAA_FLAG_SKIP_DNS_SERVER | GAA_FLAG_SKIP_MULTICAST;
    GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, nullptr, &size);
    auto* adapters = (IP_ADAPTER_ADDRESSES*)malloc(size);

    if (GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, adapters, &size) == NO_ERROR) {
        for (auto* a = adapters; a; a = a->Next) {
            if (a->IfIndex == activeIndex || a->Ipv6IfIndex == activeIndex) {

                for (auto* ua = a->FirstUnicastAddress; ua; ua = ua->Next) {
                    if (!ua->Address.lpSockaddr) continue;
                    int family = ua->Address.lpSockaddr->sa_family;
                    
                    if (family == AF_INET) {
                        wchar_t ip[INET_ADDRSTRLEN];
                        InetNtopW(AF_INET, &((sockaddr_in*)ua->Address.lpSockaddr)->sin_addr, ip, INET_ADDRSTRLEN);

                        ipv4Address = WideToUTF8(ip);

                    
                        DWORD mask = (ua->OnLinkPrefixLength == 0 ? 0 : htonl(0xFFFFFFFF << (32 - ua->OnLinkPrefixLength)));
                        IN_ADDR in;
                        in.S_un.S_addr = mask;

                        wchar_t maskStr[INET_ADDRSTRLEN];
                        InetNtopW(AF_INET, &in, maskStr, INET_ADDRSTRLEN);

                        subnetMask = WideToUTF8(maskStr);

                    }
                    else if (family == AF_INET6) {
                        wchar_t ip[INET6_ADDRSTRLEN];
                        InetNtopW(AF_INET6, &((sockaddr_in6*)ua->Address.lpSockaddr)->sin6_addr, ip, INET6_ADDRSTRLEN);
                        
                        ipv6Address = WideToUTF8(ip);
                    }
                   
                }
                
                for (auto* ga = a->FirstGatewayAddress; ga; ga = ga->Next) {
                    if (!ga->Address.lpSockaddr) continue;
                    int family = ga->Address.lpSockaddr->sa_family;

                    if (family == AF_INET) {
                        wchar_t ip[INET_ADDRSTRLEN];
                        InetNtopW(AF_INET, &((sockaddr_in*)ga->Address.lpSockaddr)->sin_addr, ip, INET_ADDRSTRLEN);

                        defaultGateway = WideToUTF8(ip);

                    }
                }

                name = WideToUTF8(a->Description);
                adapterName = WideToUTF8(a->FriendlyName);

                if (a->DnsSuffix)
                    dnsName = WideToUTF8(a->DnsSuffix);


                //type is incorrect and need to be assigned with something else.
                switch (a->IfType) {
                case IF_TYPE_ETHERNET_CSMACD: type = "Ethernet"; break;
                case IF_TYPE_IEEE80211:       type = "Wi-Fi"; break;
                case IF_TYPE_PPP:             type = "VPN / PPP"; break;
                case IF_TYPE_TUNNEL:          type = "Tunnel"; break;
                default:                      type = "Other";
                }

                HANDLE hClient;
                DWORD version;
                GUID guid;
                IIDFromString(
                    std::wstring(a->AdapterName, a->AdapterName + strlen(a->AdapterName)).c_str(),
                    &guid
                );

                if (WlanOpenHandle(2, nullptr, &version, &hClient)
                    == ERROR_SUCCESS)
                {
                    DWORD sizeSsid = 0;
                    PWLAN_CONNECTION_ATTRIBUTES attr = nullptr;

                    if (WlanQueryInterface(hClient, &guid, wlan_intf_opcode_current_connection, nullptr, &sizeSsid, (PVOID*)&attr, nullptr)
                        == ERROR_SUCCESS)
                    {
                        const auto& ssidW = attr->wlanAssociationAttributes.dot11Ssid;

                        ssid = std::string(
                            reinterpret_cast<const char*>(ssidW.ucSSID),
                            ssidW.uSSIDLength
                        );

                        WlanFreeMemory(attr);
                    }

                    WlanCloseHandle(hClient, nullptr);
                }

            }
        }
    }

    free(adapters);
    
}

#else

#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include <sstream>
#include <filesystem>

void NetworkData::Get()
{
    struct ifaddrs* ifaddr, * ifa;

    if (getifaddrs(&ifaddr) == -1) {
        perror("getifaddrs");
        return;
    }

    //Get the target Network
    std::ifstream file("/proc/net/route");
    std::string line = "";
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string iface;
        unsigned long dest, gateway;

        iss >> iface >> std::hex >> dest >> gateway;
        if (dest == 0) {   // default route
            file.close();
            adapterName = iface;

            struct in_addr gw {};
            gw.s_addr = gateway;
            defaultGateway = inet_ntoa(gw);
        }
    }
    file.close();

    if (adapterName == "")
    {
        return;
    }

    for (ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next) {
        if (!ifa->ifa_addr) continue;
        if (ifa->ifa_name != adapterName) continue;

        int family = ifa->ifa_addr->sa_family;

        if (family == AF_INET) {
            char addr[INET_ADDRSTRLEN];
            char netmask[INET_ADDRSTRLEN];

            inet_ntop(AF_INET,
                &((struct sockaddr_in*)ifa->ifa_addr)->sin_addr,
                addr, INET_ADDRSTRLEN);

            inet_ntop(AF_INET,
                &((struct sockaddr_in*)ifa->ifa_netmask)->sin_addr,
                netmask, INET_ADDRSTRLEN);

            ipv4Address = addr;
            subnetMask = netmask;
        }

        if (family == AF_INET6) {
            char addr[INET6_ADDRSTRLEN];

            inet_ntop(AF_INET6,
                &((struct sockaddr_in6*)ifa->ifa_addr)->sin6_addr,
                addr, INET6_ADDRSTRLEN);

            ipv6Address = addr;
        }

        if (type.length() == 0)
        {
            if (ifa->ifa_flags & IN_LOOPBACKNET)
                type = "Loopback";

            if (std::filesystem::exists("/sys/class/net/" + adapterName + "/wireless"))
                type = "Wi-Fi";

            if (std::filesystem::exists("/sys/class/net/" + adapterName + "/wireless"))
                type = "Wi-Fi";

            if (std::filesystem::exists("/sys/class/net/" + adapterName + "/tun_flags"))
                type = "VPN / Tunnel";

            if (std::filesystem::exists("/sys/class/net/" + adapterName + "/bridge"))
                type = "Bridge";

            type = "Ethernet";
        }
    }

    freeifaddrs(ifaddr);

    std::filesystem::path netPath = "/sys/class/net";
    netPath.make_preferred();
    std::filesystem::path devPath = std::filesystem::read_symlink(netPath / adapterName);
    devPath = std::filesystem::canonical(netPath / devPath);

    std::filesystem::path targetPath = "";

    while (devPath != "/")
    {
        std::filesystem::path devPathDevice = devPath / "device"; //used to search to path to the good deviceId file
        if (std::filesystem::exists(devPathDevice) && std::filesystem::directory_entry(devPathDevice).is_regular_file())
            targetPath = devPath;
        devPath = devPath.parent_path();
    }

    if (targetPath == "")
        return;

    std::string vendorId = "";
    std::string deviceId = "";

    //no check on this path because the target path comes from finding device
    file.open(targetPath / "device");
    std::getline(file, deviceId);
    file.close();


    if (!std::filesystem::exists(targetPath / "vendor"))
    {
        return;
    }

    file.open(targetPath / "vendor");
    std::getline(file, vendorId);
    file.close();

    //use this to get name 
    // /usr/share/misc/pci.ids

    devPath = "/usr/share/misc/pci.ids";
    devPath.make_preferred();

    if (!std::filesystem::exists(devPath))
    {
        std::cout << "no path found at " << devPath << "\nplease make sure to have pci.ids!";
        return;
    }

    std::string vendorName = "";
    std::string deviceName = "";

    file.open(devPath);
    while (std::getline(file, line))
    {
        if (line.length() < (vendorId.length() - 2)) continue;
        if (line[0] == '#') continue;
        if (line[0] == vendorId[2] && line[1] == vendorId[3] && line[2] == vendorId[4] && line[3] == vendorId[5])
        {
            int i = 4;
            while (line[i] == ' ') i++;
            vendorName = line.substr(i);
            break;
        }
    }
    while (std::getline(file, line))
    {
        if (line.length() < (deviceId.length() - 1)) continue;
        if (line[0] == '#') continue;
        if (line[0] != '\t')
        {
            std::cout << line << std::endl;
            deviceName = "ERROR";
            break;
        }
        if (line[1] == deviceId[2] && line[2] == deviceId[3] && line[3] == deviceId[4] && line[4] == deviceId[5])
        {
            int i = 5;
            while (line[i] == ' ') i++;
            deviceName = line.substr(i);
            break;
        }
    }
    file.close();

    name = vendorName + " " + deviceName;

}
#endif