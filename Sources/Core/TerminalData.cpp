#include "pch.hpp"
#include "RenderUtility/TerminalData.hpp"

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

void TerminalData::Get()
{
#ifdef _WIN32
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
		width = csbi.srWindow.Right - csbi.srWindow.Left + 1;

	unicodeSupport = true;
	colorSupport = true;
#else
	winsize w{};
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0)
		width = w.ws_col;

	const char* lang = std::getenv("LANG");
	if (lang)
	{
		std::string l(lang);
		unicodeSupport = l.find("UTF-8") != std::string::npos
			|| l.find("utf8") != std::string::npos;
	}

	const char* term = std::getenv("TERM");
	if (term)
	{
		std::string t(term);
		colorSupport = t.find("256color") != std::string::npos
			|| t.find("screen") != std::string::npos;

		if (unicodeSupport)
		{
			unicodeSupport = !(t.find("linux") != std::string::npos
				|| t.find("dumb") != std::string::npos
				|| t.find("vt100") != std::string::npos);
		}
	}
#endif
	
}