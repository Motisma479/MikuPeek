#pragma once
#include "Core/CPUData.hpp"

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

	void ParseArgs(s32 argc, char** argv);
	void RenderHelp() const;
	void RenderVersion() const;
	void RenderDebug() const;

	void NormalRender() const;
	void FileRender() const;
};