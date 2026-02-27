#pragma once

struct Color
{
	union
	{
		struct
		{
			u8 r, g, b;
		};
		u8 rgb[3];
	};

	//output a string with the format: [R,G,B]
	std::string String() const;
	//output a string in the format to add color to the terminal
	std::string ColorStr() const;
	std::string Back() const;

	static Color Create_RGBA(s32 r_, s32 g_, s32 b_);
	static Color Create_HSV(s32 h_, s32 s_, s32 v_);
	static Color Create_RGB_Hex(s32 hex_);

	static Color MIKU_CYAN;
	static Color MIKU_MAGENTA;
	static Color MIKU_GRAY;

	static Color WHITE;
	static Color GRAY;
	static Color DARK_GRAY;
	static Color BLACK;
	static Color RED;
	static Color GREEN;
	static Color BLUE;
	static Color YELLOW;
	static Color CYAN;
	static Color MAGENTA;
	static Color ORANGE;
	static Color PURPLE;

	static const char* DEFAULT;
};

std::ostream& operator<<(std::ostream& os, const Color& color);