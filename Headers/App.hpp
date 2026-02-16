#pragma once

class App
{
public:
	void Launch(u8 launchMode_) const;
private:
	void RenderHelp() const;
	void RenderVersion() const;
};