#pragma once
#define MAX_HEADER_SIZE 60

namespace UI
{
	void DrawHeader(const std::string& name_, const TerminalData& termData_);
	void ReduceByteValue(uint64_t _value, float& _valueAsFloat, std::string& _unit);
}