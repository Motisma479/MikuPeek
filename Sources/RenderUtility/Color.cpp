#include "pch.hpp"
#include "RenderUtility/Color.hpp"
#include <algorithm>

Color Color::MIKU_CYAN = { 134, 206, 203 };
Color Color::MIKU_MAGENTA = { 226, 0, 128 };
Color Color::MIKU_GRAY = { 190,200,209 };


Color Color::WHITE = { 255, 255, 255 };
Color Color::GRAY = { 128, 128, 128 };
Color Color::DARK_GRAY = { 50, 50, 50 };
Color Color::BLACK = { 0,   0,   0 };
Color Color::RED = { 255, 0,   0 };
Color Color::GREEN = { 0,   255, 0 };
Color Color::BLUE = { 0,   0,   255 };
Color Color::YELLOW = { 255, 255, 0 };
Color Color::CYAN = { 0,   255, 255 };
Color Color::MAGENTA = { 255, 0,   255 };
Color Color::ORANGE = { 255, 128, 0 };
Color Color::PURPLE = { 128, 0,   128 };

const char* Color::DEFAULT = "\033[0m";

std::string Color::String() const
{
	return "[" + std::to_string(static_cast<u32>(r)) + ", " + std::to_string(static_cast<u32>(g)) + ", " + std::to_string(static_cast<u32>(b)) + "]";
}

std::string Color::ColorStr() const
{
	return "\033[38;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
}

std::string Color::Back() const
{
	return "\033[48;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";	
}

Color Color::Create_RGBA(s32 r_, s32 g_, s32 b_)
{
	r_ = std::clamp(r_, 0, 255);
	g_ = std::clamp(g_, 0, 255);
	b_ = std::clamp(b_, 0, 255);
	return {
		static_cast<u8>(r_),
		static_cast<u8>(g_),
		static_cast<u8>(b_)
	};
}


Color Color::Create_HSV(s32 h_, s32 s_, s32 v_)
{
	u8 r = 0;
	u8 g = 0;
	u8 b = 0;

	if (s_ == 0) {
		r = g = b = static_cast<u8>(std::lround((v_ * 255) * 0.01f));
		return{ r,g,b };
	}

	float f, p, q, t, __h;
	int i;

	__h = h_ / 60.f; // sector 0 to 5
	i = static_cast<s32>(std::floor(__h));
	f = __h - i; // fractional part of h
	p = (v_ * 0.01f) * (1 - (s_ * 0.01f));
	q = (v_ * 0.01f) * (1 - (s_ * 0.01f) * f);
	t = (v_ * 0.01f) * (1 - (s_ * 0.01f) * (1 - f));

	switch (i) {
	case 0:
		r = static_cast<u8>(std::lround((v_ * 255) * 0.01f));
		g = static_cast<u8>(std::lround(t * 255));
		b = static_cast<u8>(std::lround(p * 255));
		break;
	case 1:
		r = static_cast<u8>(std::lround(q * 255));
		g = static_cast<u8>(std::lround((v_ * 255) * 0.01f));
		b = static_cast<u8>(std::lround(p * 255));
		break;
	case 2:
		r = static_cast<u8>(std::lround(p * 255));
		g = static_cast<u8>(std::lround((v_ * 255) * 0.01f));
		b = static_cast<u8>(std::lround(t * 255));
		break;
	case 3:
		r = static_cast<u8>(std::lround(p * 255));
		g = static_cast<u8>(std::lround(q * 255));
		b = static_cast<u8>(std::lround((v_ * 255) * 0.01f));
		break;
	case 4:
		r = static_cast<u8>(std::lround(t * 255));
		g = static_cast<u8>(std::lround(p * 255));
		b = static_cast<u8>(std::lround((v_ * 255) * 0.01f));
		break;
	default: // case 5:
		r = static_cast<u8>(std::lround((v_ * 255) * 0.01f));
		g = static_cast<u8>(std::lround(p * 255));
		b = static_cast<u8>(std::lround(q * 255));
		break;
	}
	return{ r,g,b };
}

Color Color::Create_RGB_Hex(s32 hex_)
{
	s32 r = (hex_ >> 16) & 0xFF;
	s32 g = (hex_ >> 8) & 0xFF;
	s32 b = hex_ & 0xFF;
	return {
		static_cast<u8>(r),
		static_cast<u8>(g),
		static_cast<u8>(b)
	};
}

std::ostream& operator<<(std::ostream& os, const Color& color)
{
	os << "\033[38;2;" + std::to_string(color.r) + ";" + std::to_string(color.g) + ";" + std::to_string(color.b) + "m";
	return os;
}