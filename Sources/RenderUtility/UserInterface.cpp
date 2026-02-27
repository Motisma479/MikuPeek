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

void UI::ReduceByteValue(u64 value_, f64& valueAsf64_, std::string& unit_)
{
	if (value_ >= 1073741824)
	{
		valueAsf64_ = value_ / 1073741824.f;
		unit_ = "GB";
	}
	else if (value_ >= 1048576)
	{
		valueAsf64_ = value_ / 1048576.f;
		unit_ = "MB";
	}
	else if (value_ >= 1024)
	{
		valueAsf64_ = value_ / 1024.f;
		unit_ = "KB";
	}
	else
	{
		//if you endup here you are using a potato
		valueAsf64_ = value_;
		unit_ = "B";
	}
}

void UI::DrawProgressbar(const TerminalData & termData_, u64 total_, u64 free_)
{
	u64 used = total_ - free_;
	f32 freePercent = free_ * 100.f / total_;
	f32 usedPercent = used * 100.f / total_;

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

std::string UI::AddPadding(const std::string& text_, const TerminalData& termData_)
{
	if (termData_.unicodeSupport)
	{
		if (termData_.colorSupport)
		{
			return Color::MIKU_GRAY.ColorStr() + "\xe2\x96\x8c" + Color::DEFAULT + text_;
		}
		else
		{
			return "\xe2\x96\x8c" + text_;
		}
	}
	else
	{
		return " " + text_;
	}
}
