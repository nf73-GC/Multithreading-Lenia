#include "PerlinNoise.h"

#include <algorithm>
#include <iostream>

#include "defines.h"

std::vector<int> PerlinNoise::m_permutation_table = {};

float PerlinNoise::Perlin(float x, float y, float frequency)
{
	if (m_permutation_table.empty())
		InitTable();

	x *= frequency;
	y *= frequency;

	int X = (int)std::floor(x) & 255;
	int Y = (int)std::floor(y) & 255;

	float xf = x - std::floor(x);
	float yf = y - std::floor(y);

	const vec2 topRight = vec2(xf - 1.f, yf - 1.f);
	const vec2 topLeft = vec2(xf, yf - 1.f);
	const vec2 bottomRight = vec2(xf - 1.f, yf);
	const vec2 bottomLeft = vec2(xf, yf);

	const int valueTopRight = m_permutation_table[m_permutation_table[X + 1] + Y + 1];
	const int valueTopLeft = m_permutation_table[m_permutation_table[X] + Y + 1];
	const int valueBottomRight = m_permutation_table[m_permutation_table[X + 1] + Y];
	const int valueBottomLeft = m_permutation_table[m_permutation_table[X] + Y];

	const float dotTopRight = Dot(topRight, GetConstantVector(valueTopRight));
	const float dotTopLeft = Dot(topLeft, GetConstantVector(valueTopLeft));
	const float dotBottomRight = Dot(bottomRight, GetConstantVector(valueBottomRight));
	const float dotBottomLeft = Dot(bottomLeft, GetConstantVector(valueBottomLeft));
	
	const float u = Fade(xf);
	const float v = Fade(yf);

	float result = Lerp(Lerp(dotBottomLeft, dotTopLeft, v), Lerp(dotBottomRight, dotTopRight, v), u);

	return result;
}

float PerlinNoise::FractalBrownianMotion(float x, float y, float frequency, int numOctaves)
{
	if (m_permutation_table.empty())
		InitTable();

	float result = 0.0f;
	float amplitude = 1.0f;

	for (int octave = 0; octave < numOctaves; octave++) {
		const float n = amplitude * Perlin(x, y, frequency);
		result += n;

		amplitude *= 0.5f;
		frequency *= 2.0f;
	}

	result = std::clamp(result, -1.f, 1.f);

	return result;
}

float PerlinNoise::Generate(float x, float y, float frequency, int numOctaves)
{
	if (m_permutation_table.empty())
		InitTable();

	float result = FractalBrownianMotion(x, y, frequency, numOctaves);
	return (result + 1.f) / 2.f;
}

void PerlinNoise::InitTable()
{
	m_permutation_table.clear();

	for (int i = 0; i < 256; ++i)
	{
		m_permutation_table.push_back(i);
	}

	Shuffle();

	//to 512
	for (int i = 0; i < 256; ++i)
	{
		m_permutation_table.push_back(m_permutation_table[i]);
	}
}

void PerlinNoise::Shuffle()
{
	for (size_t i = m_permutation_table.size() - 1; i > 0; i--)
	{
		const int index = rand() % i;
		const int tmp_val = m_permutation_table[i];

		m_permutation_table[i] = m_permutation_table[index];
		m_permutation_table[index] = tmp_val;
	}
}

float PerlinNoise::Fade(float t)
{
	//6t^5 -15t^4 +10t^3 optimized
	return ((6 * t - 15) * t + 10) * t * t * t;
}

float PerlinNoise::Lerp(float a, float b, float t)
{
	return a + t * (b - a);
}

float PerlinNoise::Dot(vec2 a, vec2 b)
{
	return a.x*b.x + a.y*b.y;
}

vec2 PerlinNoise::GetConstantVector(int v)
{
	int h = v % 3;

	switch (h)
	{
	case 0:
		return vec2(1.f, 1.f);
	case 1:
		return vec2(-1.f, 1.f);
	case 2:
		return vec2(-1.f, -1.f);
	default:
		return vec2(1.f, -1.f);
	}
}
