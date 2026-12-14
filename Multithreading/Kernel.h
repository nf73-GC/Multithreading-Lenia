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

	static float inv_2_sigmasigma;

	static std::unordered_map<std::thread::id, lua_State*> luaStates;

	static std::string bodyGrowthLua;
	static std::string bodyShellLua;

	static std::string luaGrowthFuntionDeclaration;
	static std::string luaShellFuntionDeclaration;

	static const char* luaGrowthFuntionName;
	static const char* luaShellFuntionName;

	static bool TryOverrideGrowth(const char* functionBody);
	static bool TryOverrideShell(const char* functionBody);

	static float Growth(float u, lua_State* state);
	static float Shell(float r, lua_State* state);

	static lua_State* GetLuaState();
	static void CloseLuaStates();
};

#endif