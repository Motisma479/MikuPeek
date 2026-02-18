#pragma once

class App
{
public:
	App();
	void Launch(u8 launchMode_) const;
private:
	TerminalData _termData;

	void RenderHelp() const;
	void RenderVersion() const;
	void RenderDebug() const;
};