#pragma once

class NetworkData
{
public:
	std::string name = "";
	std::string adapterName = "";
	std::string dnsName = "";
	std::string ssid = "";
	std::string type = "";
	std::string ipv6Address = "";
	std::string ipv4Address = "";
	std::string subnetMask = "";
	std::string defaultGateway = "";

	u64 Send = 0;
	u64 Receive = 0;

	void Get();
};