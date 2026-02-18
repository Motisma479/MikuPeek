#include "pch.hpp"
#include "App.hpp"

#include "RenderUtility/LogoRender.hpp"
#include "RenderUtility/UserInterface.hpp"

App::App()
{
	_termData.Get();
}

void App::Launch(u8 LaunchMode_) const
{
	switch (LaunchMode_)
	{
	case 0:
		

		break;
	case 1:
		RenderHelp();
		break;
	case 2:
		RenderVersion();
		break;
	case 4:
		RenderDebug();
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
		<< "-v        / --version         : Show the tool version.\n"
		<< "-w        / --white           : The tool wont use color."
		<< std::endl;
}

void App::RenderVersion() const
{
	std::cout << "v" << MIKU_PEEK_VERSION << std::endl;
}

void App::RenderDebug() const
{
	std::cout << "Terminal Data:\n    widht           : " << _termData.width
		<< "\n    unicode support : " << _termData.unicodeSupport
		<< "\n    color support   : " << _termData.colorSupport << "\n" << std::endl;

	std::cout << "Color Test:\n    " << Color::RED << "test " << Color::GREEN << "test " << Color::BLUE << "test " << Color::DEFAULT << "\n    "
		<< Color::YELLOW << "test " << Color::CYAN << "test " << Color::MAGENTA << "test " << Color::DEFAULT << "\n    "
		<< Color::ORANGE << "test " << Color::PURPLE << "test " << Color::DEFAULT << "\n    "
		<< Color::WHITE << "test " << Color::BLACK << "test " << Color::GREY << "test " << Color::DEFAULT << "\n    "
		<< Color::MIKU_CYAN << "test " << Color::MIKU_MAGENTA << "test " << Color::MIKU_GRAY << "test " << Color::DEFAULT << "\n    "
		<< Color::RED.Back() << "test " << Color::GREEN.Back() << "test " << Color::BLUE.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::YELLOW.Back() << "test " << Color::CYAN.Back() << "test " << Color::MAGENTA.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::ORANGE.Back() << "test " << Color::PURPLE.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::WHITE.Back() << "test " << Color::BLACK.Back() << "test " << Color::GREY.Back() << "test " << Color::DEFAULT << "\n    "
		<< Color::MIKU_CYAN.Back() << "test " << Color::MIKU_MAGENTA.Back() << "test " << Color::MIKU_GRAY.Back() << "test " << Color::DEFAULT << "\n" << std::endl;

	std::cout << "Rendrer Help:\n";
	RenderHelp();

	std::cout << "\nRendrer Version:\n";
	RenderVersion();

	std::cout << "\nRendrer Logo:\n";
	RenderLogo();

	std::cout << "\nRendrer Logo no color:\n";
	RenderLogoNoColor();

	std::cout << "\nRendrer Logo no unicode no color:\n";
	RenderLogoNoUnicodeNoColor();

	std::cout << "\nRendrer Title:\n";
	RenderTitle();

	std::cout << "\nRendrer Title no color:\n";
	RenderTitleNoColor();

	std::cout << "\nRendrer Title no unicode no color:\n";
	RenderTitleNoUnicodeNoColor();

	std::cout << "\nRendrer Header:\n";
	UI::DrawHeader("FOO", _termData);
}