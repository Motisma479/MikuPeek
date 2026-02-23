#include "pch.hpp"
#include "RenderUtility/UserInterface.hpp"

#include <format>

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

void UI::DrawSeparator(const TerminalData& termData_)
{
	u32 length = 0;
	if (termData_.width < MAX_HEADER_SIZE + 2)
	{
		length = (termData_.width - 2);
	}
	else
	{
		length = MAX_HEADER_SIZE;
	}

	if (termData_.unicodeSupport)
	{
		std::string str;
		while (--length) str += "\xE2\x94\x80";
		std::cout << " " << str << " \n";
	}
	else
		std::cout << " " << std::string(length, '-') << " \n";
}

void UI::ReduceByteValue(u64 _value, f64& _valueAsf64, std::string& _unit)
{
	if (_value >= 1073741824)
	{
		_valueAsf64 = _value / 1073741824.f;
		_unit = "GB";
	}
	else if (_value >= 1048576)
	{
		_valueAsf64 = _value / 1048576.f;
		_unit = "MB";
	}
	else if (_value >= 1024)
	{
		_valueAsf64 = _value / 1024.f;
		_unit = "KB";
	}
	else
	{
		//if you endup here you are using a potato
		_valueAsf64 = _value;
		_unit = "B";
	}
}

void UI::DrawProgressbar(const TerminalData & termData_, u64 total, u64 free)
{
	u64 used = total - free;
	f32 freePercent = free * 100.f / total;
	f32 usedPercent = used * 100.f / total;

	u32 len = 20;
	std::string result;
	result.reserve(len);

	if (termData_.unicodeSupport)
	{
		f32 emptyLength = freePercent * len /100.f;
		u32 emptyLengthTrunc = emptyLength;
		bool half = 0;
		if (emptyLengthTrunc < emptyLength) half = 1;

		u32 full = len - (emptyLengthTrunc + half);

		for (int i = 0; i < full; i++) result += "\xe2\x96\x88";
		if (half) result += "\xe2\x96\x8c";
		for (int i = 0; i < emptyLengthTrunc; i++) result += " ";

		if(termData_.colorSupport)
			std::cout << " |" << Color::Create_HSV(freePercent,90,100) << Color::DARK_GRAY.Back() << result << Color::DEFAULT << "|\n";
		else
			std::cout << " |" << result << "|\n";
	}
	else
	{
		u32 emptyLength = std::floor(freePercent * len / 100.0);
		u32 full = len - emptyLength;
		for (int i = 0; i < full; i++) result += "#";
		for (int i = 0; i < emptyLength; i++) result += "-";

		std::cout << " |" << result << "|\n";
	}
	std::cout << std::format(" free: {:>5.2f}%\n used: {:>5.2f}%\n", freePercent, usedPercent);
}