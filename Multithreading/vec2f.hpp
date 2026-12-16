#ifndef VEC2F_HPP
#define VEC2F_HPP

struct vec2f
{
	float x = 0, y = 0;

	vec2f() = default;
	vec2f(float _x, float _y) : x(_x), y(_y) {};
};

struct vec2i
{
	int x = 0, y = 0;

	vec2i() = default;
	vec2i(int _x, int _y) : x(_x), y(_y) {};
};

#endif
