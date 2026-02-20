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
	std::string right(std::ceil(halfLength), ' ');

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

void UI::ReduceByteValue(uint64_t _value, float& _valueAsFloat, std::string& _unit)
{
	if (_value >= 1073741824)
	{
		_valueAsFloat = _value / 1073741824.f;
		_unit = "GB";
	}
	else if (_value >= 1048576)
	{
		_valueAsFloat = _value / 1048576.f;
		_unit = "MB";
	}
	else if (_value >= 1024)
	{
		_valueAsFloat = _value / 1024.f;
		_unit = "KB";
	}
	else
	{
		//if you endup here you are using a potato
		_valueAsFloat = _value;
		_unit = "B";
	}
}