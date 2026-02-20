#pragma once

class CPUData
{
public:
	std::string name  = "";
	u64 sockets       = 0;
	u64 physicalCores = 0;
	u64 logicalCores  = 0;
	f64 baseFrequency = 0.0;

	void Get();
};