#include "Pixel.h"
#include <immintrin.h>

#include <iostream>

Pixel::Pixel(uint16_t _color)
{
	color = _color;
}

Pixel::Pixel(uint8_t _r, uint8_t _g, uint8_t _b)
{
	color = ((uint16_t)(_r >> 3) << 11) | ((uint16_t)(_g >> 2) << 5) | ((uint16_t)(_b >> 3));
}

Pixel Pixel::Interpolate(Pixel const& a, Pixel const& b, float ratio)
{
	unsigned char r1 = (a.color >> 11);
	unsigned char g1 = (a.color >> 5) & 0b111111;
	unsigned char b1 = (a.color) & 0b11111;

	return Pixel
	(
		(uint16_t)(((b.color >> 11) - r1) * ratio + r1) << 11 |
		(uint16_t)((((b.color >> 5) & 0b111111) - g1) * ratio + g1) << 5 |
		(uint16_t)((((b.color) & 0b11111) - b1) * ratio + b1)
	);
}
