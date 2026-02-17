#pragma once
#include "RenderUtility/TerminalData.hpp"

class App
{
public:
	App();
	void Launch(u8 launchMode_) const;
private:
	TerminalData termData;

	void RenderHelp() const;
	void RenderVersion() const;
};