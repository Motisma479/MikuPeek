#include "pch.hpp"
#include "App.hpp"

#include "RenderUtility/Color.hpp"

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

int get_terminal_width() {
#ifdef _WIN32
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
		return csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
	winsize w{};
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0)
		return w.ws_col;
#endif
	return -1; //default
}

void App::Launch(u8 LaunchMode_) const
{
	switch (LaunchMode_)
	{
	case 0:
		std::cout << Color::RED << "test " << Color::GREEN << "test " << Color::BLUE << "test\n" << Color::DEFAULT;
		std::cout << Color::MIKU_CYAN << "test " << Color::MIKU_MAGENTA << "test " << Color::MIKU_GRAY << "test\n" << Color::DEFAULT;
		RenderHelp();
		RenderVersion();
		std::cout << Color::MIKU_CYAN << " \xe2\x96\x9f\xe2\x96\x88" << Color::MIKU_MAGENTA << "\xe2\x96\x90\xe2\x96\x8c" << Color::MIKU_CYAN << "\xe2\x96\x9f\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x99" << Color::MIKU_MAGENTA << "\xe2\x96\x90\xe2\x96\x8c" << Color::MIKU_CYAN << "\xe2\x96\x88\xe2\x96\x99\n"
			<< "\xe2\x96\x9f\xe2\x96\x88\xe2\x96\x88" << Color::MIKU_MAGENTA << "\xe2\x96\x9d\xe2\x96\x98" << Color::MIKU_CYAN << "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x9c\xe2\x96\x8c\xe2\x96\x88\xe2\x96\x88" << Color::MIKU_MAGENTA << "\xe2\x96\x9d\xe2\x96\x98" << Color::MIKU_CYAN << "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x99\n"
			<< "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x8c \xe2\x96\x8c  \xe2\x96\x98 \xe2\x96\x90 \xe2\x96\x90\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\n"
			<< "\xe2\x96\x9f\xe2\x96\x88\xe2\x96\x88\xe2\x96\x8c \xe2\x96\x9a\xe2\x96\x84\xe2\x96\x84\xe2\x96\x84\xe2\x96\x84\xe2\x96\x9e \xe2\x96\x90\xe2\x96\x88\xe2\x96\x88\xe2\x96\x99\n"
			<< "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x96        \xe2\x96\x97\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\n"
			<< " \xe2\x96\x9c\xe2\x96\x88\xe2\x96\x9b        \xe2\x96\x9c\xe2\x96\x88\xe2\x96\x9b" << Color::DEFAULT << std::endl;

		std::cout << get_terminal_width() << std::endl;
		break;
	case 1:
		RenderHelp();
		break;
	case 2:
		RenderVersion();
		break;
	case 4:
		std::cout << Color::RED << "test " << Color::GREEN << "test " << Color::BLUE << "test" << Color::DEFAULT << "\n"
		<< Color::YELLOW << "test " << Color::CYAN << "test " << Color::MAGENTA << "test" << Color::DEFAULT << "\n"
		<< Color::ORANGE << "test " << Color::PURPLE << "test" << Color::DEFAULT << "\n"
		<< Color::WHITE << "test " << Color::BLACK << "test " << Color::GREY << "test" << Color::DEFAULT << "\n"
		<< Color::MIKU_CYAN << "test " << Color::MIKU_MAGENTA << "test " << Color::MIKU_GRAY << "test" << Color::DEFAULT << "\n";
		std::cout << Color::RED.Back() << "test " << Color::GREEN.Back() << "test " << Color::BLUE.Back() << "test" << Color::DEFAULT << "\n"
			<< Color::YELLOW.Back() << "test " << Color::CYAN.Back() << "test " << Color::MAGENTA.Back() << "test" << Color::DEFAULT << "\n"
			<< Color::ORANGE.Back() << "test " << Color::PURPLE.Back() << "test" << Color::DEFAULT << "\n"
			<< Color::WHITE.Back() << "test " << Color::BLACK.Back() << "test " << Color::GREY.Back() << "test" << Color::DEFAULT << "\n"
			<< Color::MIKU_CYAN.Back() << "test " << Color::MIKU_MAGENTA.Back() << "test " << Color::MIKU_GRAY.Back() << "test" << Color::DEFAULT << "\n";

		RenderHelp();
		RenderVersion();
		std::cout << Color::MIKU_CYAN << " \xe2\x96\x9f\xe2\x96\x88" << Color::MIKU_MAGENTA << "\xe2\x96\x90\xe2\x96\x8c" << Color::MIKU_CYAN << "\xe2\x96\x9f\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x99" << Color::MIKU_MAGENTA << "\xe2\x96\x90\xe2\x96\x8c" << Color::MIKU_CYAN << "\xe2\x96\x88\xe2\x96\x99\n"
			<< "\xe2\x96\x9f\xe2\x96\x88\xe2\x96\x88" << Color::MIKU_MAGENTA << "\xe2\x96\x9d\xe2\x96\x98" << Color::MIKU_CYAN << "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x9c\xe2\x96\x8c\xe2\x96\x88\xe2\x96\x88" << Color::MIKU_MAGENTA << "\xe2\x96\x9d\xe2\x96\x98" << Color::MIKU_CYAN << "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x99\n"
			<< "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x8c \xe2\x96\x8c  \xe2\x96\x98 \xe2\x96\x90 \xe2\x96\x90\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\n"
			<< "\xe2\x96\x9f\xe2\x96\x88\xe2\x96\x88\xe2\x96\x8c \xe2\x96\x9a\xe2\x96\x84\xe2\x96\x84\xe2\x96\x84\xe2\x96\x84\xe2\x96\x9e \xe2\x96\x90\xe2\x96\x88\xe2\x96\x88\xe2\x96\x99\n"
			<< "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x96        \xe2\x96\x97\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\n"
			<< " \xe2\x96\x9c\xe2\x96\x88\xe2\x96\x9b        \xe2\x96\x9c\xe2\x96\x88\xe2\x96\x9b" << Color::DEFAULT << std::endl;

		std::cout << get_terminal_width() << std::endl;
		break;
	default:
		break;
	}
}

void App::RenderHelp() const
{
	//std::cout << Color::RED << "Hello World " << Color::DEFAULT << MIKU_PEEK_VERSION << "\n" << Color::RED.String();
	std::cout << "usage: miku [option][arg] ...\nOptions:\n"
		<< "-h        / --help            : Show the help menu (this).\n"
		<< "-o <path> / --output <path>   : Write output to the specified path (defaults to the execution directory).\n"
		<< "-r        / --realtime        : Will launch the tool in real-time mode.\n"
		<< "-u <unit> / --unit <unit>     : Select units: standard (K), metric (\xc2\xb0\x43), imperial (\xc2\xb0\x46).\n"
		<< "-v        / --version         : Show the tool version."
		<< std::endl;
}

void App::RenderVersion() const
{
	std::cout << "v" << MIKU_PEEK_VERSION << std::endl;
}
