#pragma once
#define MAX_HEADER_SIZE 60

namespace UI
{
	void DrawHeader(const std::string& name_, const TerminalData& termData_);
	void DrawSeparator(const TerminalData& termData_);
	void ReduceByteValue(u64 value_, f64& valueAsf64_, std::string& unit_);
	void DrawProgressbar(const TerminalData& termData_, u64 total_, u64 free_);
	std::string AddPadding(const std::string& text_, const TerminalData& termData_);
}