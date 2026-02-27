#pragma once
#include "Core/CPUData.hpp"
#include "Core/DiskData.hpp"
#include "Core/GPUData.hpp"
#include "Core/NetworkData.hpp"
#include "Core/RAMData.hpp"

class App
{
public:
	App(s32 argc, char** argv);
	void Launch() const;
private:
	TerminalData _termData;
	u8 _launchMode = 0;
	u8 _unit = 0;

	CPUData _cpu;
	RAMData _ram;
	DiskData _disk;
	std::vector<GPUData> _gpus;
	NetworkData _net;

	void ParseArgs(s32 argc, char** argv);
	void RenderHelp() const;
	void RenderVersion() const;
	void RenderDebug() const;

	void NormalRender() const;
	void FileRender() const;
};