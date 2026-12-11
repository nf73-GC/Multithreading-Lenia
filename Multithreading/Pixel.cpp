#include "Pixel.h"
#include <immintrin.h>

#include <iostream>

Pixel::Pixel(uint16_t _color)
{
	color = _color;
}

Pixel::Pixel(uint8_t _r, uint8_t _g, uint8_t _b)
{
	for (int i = 0; i < 5; ++i)
	{
		color <<= 1;
		color |= ( (_r & 0b1000'0000) != 0);

		_r <<= 1;
	}

	for (int i = 0; i < 6; ++i)
	{
		color <<= 1;
		color |= ( (_g & 0b1000'0000) != 0);

		_g <<= 1;
	}

	for (int i = 0; i < 5; ++i)
	{
		color <<= 1;
		color |= ( (_b & 0b1000'0000) != 0);

		_b <<= 1;
	}
}

Pixel Pixel::Interpolate(Pixel const& a, Pixel const& b, float ratio)
{
	unsigned char r1 = (a.color >> 11);
	unsigned char r2 = (b.color >> 11);

	unsigned char g1 = (a.color >> 6) & 0b111111;
	unsigned char g2 = (b.color >> 6) & 0b111111;

	unsigned char b1 = (a.color) & 0b11111;
	unsigned char b2 = (b.color) & 0b11111;

	return Pixel
	(
		(uint16_t)((r2 - r1) * ratio + r1) << 11 |
		(uint16_t)((g2 - g1) * ratio + g1) << 6 |
		(uint16_t)((b2 - b1) * ratio + b1)
	);
}
