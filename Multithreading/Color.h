#ifndef COLOR_H
#define COLOR_H

#include <stdint.h>

//0 to 255
struct Color
{
	uint8_t r = 0, g = 0, b = 0, a = 255;

	Color() = default;
	Color(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a = 255) : r(_r), g(_g), b(_b), a(_a) {};
};

#endif