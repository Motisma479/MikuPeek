#pragma once

class App
{
public:
	App();
	void ParseArgs(s32 argc, char** argv);
	void Launch() const;
private:
	TerminalData _termData;
	u8 _launchMode = 0;
	u8 _unit = 0;

	void RenderHelp() const;
	void RenderVersion() const;
	void RenderDebug() const;
};