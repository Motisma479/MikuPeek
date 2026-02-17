#pragma once

class TerminalData
{
public:
	s32 width           = -1;
	bool unicodeSupport = false;
	bool colorSupport   = false;
	
	//GetTerminalData
	void Get();
};