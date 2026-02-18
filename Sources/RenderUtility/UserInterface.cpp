#include "pch.hpp"
#include "RenderUtility/UserInterface.hpp"

void UI::DrawHeader(const std::string& name_, const TerminalData& termData_)
{
	f32 halfLength = 0;
	
	if (termData_.width < MAX_HEADER_SIZE + 2)
	{
		halfLength = ((termData_.width - 2) - name_.length()) / 2.f;
	}
	else
	{
		halfLength = (MAX_HEADER_SIZE - name_.length())/2.f;
	}

	std::string left(std::floor(halfLength), ' ');
	std::string right(std::ceill(halfLength), ' ');

	Color text;
	Color back;
	if (termData_.colorSupport)
	{
		text = Color::MIKU_MAGENTA;
		back = Color::MIKU_CYAN;
	}
	else
	{
		text = Color::BLACK;
		back = Color::WHITE;
	}
	std::cout << " " << text << back.Back() << left << name_ << right << Color::DEFAULT << " \n";

}