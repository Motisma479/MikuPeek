#pragma once
#define MAX_HEADER_SIZE 60

namespace UI
{
	void DrawHeader(const std::string& name_, const TerminalData& termData_);
	void DrawSeparator(const TerminalData& termData_);
	void ReduceByteValue(u64 _value, f64& _valueAsf64, std::string& _unit);
	void DrawProgressbar(const TerminalData& termData_, u64 total, u64 free);
}