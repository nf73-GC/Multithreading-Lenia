#ifndef KERNEL_H
#define KERNEL_H

#include <functional>
#include <vector>

extern "C" {
	#include <lua.h>
	#include <lauxlib.h>
	#include <lualib.h>
}

struct Kernel
{
	static int influence_range;

	//define .size() rings with float influence around a cell
	static std::vector<float> skeleton;

	//2D Grid which stores the influence around a Cell
	//[ ][ ][ ]
	//[ ][x][ ]
	//[ ][ ][ ]

	static std::vector<std::vector<float>> K;

	static float mu;
	static float sigma;

	static float inv_2_sigmasigma;

	static lua_State* luaState;

	static const char* growthLua;
	static const char* shellLua;

	static float Growth(float u);
	static float Shell(float r);
};

#endif