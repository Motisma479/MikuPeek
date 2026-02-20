#pragma once

class GPUData
{
public:
	std::string name = "";
	u64 dedicatedVRAM = 0;
	u64 sharedVRAM = 0;

	static std::vector<GPUData> GetAll();
};