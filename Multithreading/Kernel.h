#ifndef KERNEL_H
#define KERNEL_H

#include <functional>
#include <vector>
#include <string>
#include <mutex>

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

	static const char* baseBodyGrowthLua;
	static const char* baseBodyShellLua;

	static std::string luaGrowthFuntionDeclaration;
	static std::string luaShellFuntionDeclaration;

	static const char* luaGrowthFuntionName;
	static const char* luaShellFuntionName;

	static bool TryOverrideGrowth(const char* functionBody, lua_State* state);
	static bool TryOverrideShell(const char* functionBody, lua_State* state);

	static float Growth(float u, lua_State* state);
	static float Shell(float r, lua_State* state);

	static lua_State* GetLuaState();
	static void CloseLuaState(lua_State* state);
};

#endif