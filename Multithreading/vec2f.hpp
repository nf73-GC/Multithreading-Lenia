#ifndef VEC2F_HPP
#define VEC2F_HPP

struct vec2f
{
	float x = 0, y = 0;

	vec2f() = default;
	vec2f(float _x, float _y) : x(_x), y(_y) {};
};

#endif
