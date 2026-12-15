#ifndef KERNEL_H
#define KERNEL_H

#include <functional>
#include <vector>
#include <string>
#include <thread>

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

	static lua_State* luaState;

	static std::string bodyGrowthLua;
	static std::string bodyShellLua;

	static std::string luaGrowthFuntionDeclaration;
	static std::string luaShellFuntionDeclaration;

	static const char* luaGrowthFuntionName;
	static const char* luaShellFuntionName;

	static bool TryOverrideGrowth(std::string functionBody);
	static bool TryOverrideShell(std::string functionBody);

	static float Growth(float u);
	static float Shell(float r);

	static void InitLuaState();
	static void CloseLuaState();
};

#endif