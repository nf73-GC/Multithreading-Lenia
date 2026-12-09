#include "Pixel.h"
#include <immintrin.h>

Pixel::Pixel(float _r, float _g, float _b) : r(_r), g(_g), b(_b) {}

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
	return Pixel(r * value, g * value, b * value);
}