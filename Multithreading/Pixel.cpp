#include "Pixel.h"
#include <immintrin.h>

Pixel::Pixel(uint8_t _r, uint8_t _g, uint8_t _b) : r(_r), g(_g), b(_b) {}

Pixel Pixel::Add(Pixel const& other) const
{
	return Pixel(r + other.r, g + other.g, b + other.b);
}

Pixel Pixel::Sub(Pixel const& other) const
{
	return Pixel(r - other.r, g - other.g, b - other.b);
}

Pixel Pixel::Mul(float value) const
{
	return Pixel((float)r * value, (float)g * value, (float)b * value);
}

Pixel Pixel::Interpolate(Pixel const& a, Pixel const& b, float ratio)
{
	return Pixel
	(
		a.r + (b.r - a.r) * ratio,
		a.g + (b.g - a.g) * ratio,
		a.b + (b.b - a.b) * ratio
	);
}
