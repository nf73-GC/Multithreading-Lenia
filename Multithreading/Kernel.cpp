#include "Kernel.h"
#include <iostream>

std::vector<std::vector<float>> Kernel::K = {};

int Kernel::influence_range = 8;
std::vector<float> Kernel::skeleton = { 1.f };

float Kernel::mu = 0.13f;
float Kernel::sigma = 0.013f;

std::string Kernel::bodyGrowthLua = 
		"local inv_2_sigmasigma = 1.0 / (2.0 * sigma * sigma)\n"
		"local umu = u - mu\n"
		"return -1.0 + 2.0 * math.exp(-(umu * umu) * inv_2_sigmasigma)";

std::string Kernel::bodyShellLua =
		"return math.exp(2.0 - (2.0 / (4.0 * r * (1.0 - r))))";

std::string Kernel::luaGrowthFuntionDeclaration = "function GrowthFunction(u, mu, sigma)";
std::string Kernel::luaShellFuntionDeclaration = "function ShellFunction(r)";

const char* Kernel::luaGrowthFuntionName = "GrowthFunction";
const char* Kernel::luaShellFuntionName = "ShellFunction";

lua_State* Kernel::luaState = nullptr;

bool Kernel::TryOverrideGrowth(std::string functionBody)
{
	std::string function = luaGrowthFuntionDeclaration + functionBody + std::string("\nend");
	if (luaL_dostring(luaState, function.c_str()) != LUA_OK)
	{
		lua_pop(luaState, 1);
		return false;
	}

	int top = lua_gettop(luaState);

	lua_getglobal(luaState, luaGrowthFuntionName);
	lua_pushnumber(luaState, 0.5f);
	lua_pushnumber(luaState, mu);
	lua_pushnumber(luaState, sigma);

	const int arguments_count = 3;
	const int returnvalues_count = 1;

	if (lua_pcall(luaState, arguments_count, returnvalues_count, 0) != LUA_OK)
	{
		std::cerr << lua_tostring(luaState, -1) << std::endl;
		lua_pop(luaState, 1);
		function = luaGrowthFuntionDeclaration + bodyGrowthLua + std::string("\nend");
		luaL_dostring(luaState, function.c_str());
		return false;
	}

	int numReturn = lua_gettop(luaState) - top;
	if (numReturn != 1)
	{
		std::cerr << "GrowthFunction should only return 1 number value, currenly returning " << numReturn << " values" << std::endl;
		lua_pop(luaState, numReturn);
		function = luaGrowthFuntionDeclaration + bodyGrowthLua + std::string("\nend");
		luaL_dostring(luaState, function.c_str());
		return false;
	}

	if (!lua_isnumber(luaState, -1))
	{
		std::cerr << "ShellFunction should only return 1 number value" << std::endl;
		lua_pop(luaState, numReturn);
		function = luaGrowthFuntionDeclaration + bodyGrowthLua + std::string("\nend");
		luaL_dostring(luaState, function.c_str());
		return false;
	}

	bodyGrowthLua = functionBody;

	return true;
}

bool Kernel::TryOverrideShell(std::string functionBody)
{
	std::string function = luaShellFuntionDeclaration + functionBody + std::string("\nend");
	if (luaL_dostring(luaState, function.c_str()) != LUA_OK)
	{
		lua_pop(luaState, 1);
		return false;
	}

	int top = lua_gettop(luaState);

	lua_getglobal(luaState, luaShellFuntionName);
	lua_pushnumber(luaState, 0.5f);

	const int arguments_count = 1;
	const int returnvalues_count = 1;

	if (lua_pcall(luaState, arguments_count, returnvalues_count, 0) != LUA_OK)
	{
		std::cerr << lua_tostring(luaState, -1) << std::endl;
		lua_pop(luaState, 1);
		function = luaShellFuntionDeclaration + bodyShellLua + std::string("\nend");
		luaL_dostring(luaState, function.c_str());
		return false;
	}

	int numReturn = lua_gettop(luaState) - top;
	if (numReturn != 1)
	{
		std::cerr << "ShellFunction should only return 1 number value, currenly returning " << numReturn << " values" << std::endl;
		lua_pop(luaState, numReturn);
		function = luaShellFuntionDeclaration + bodyShellLua + std::string("\nend");
		luaL_dostring(luaState, function.c_str());
		return false;
	}

	if (!lua_isnumber(luaState, -1))
	{
		std::cerr << "ShellFunction should only return 1 number value" << std::endl;
		lua_pop(luaState, numReturn);
		function = luaShellFuntionDeclaration + bodyShellLua + std::string("\nend");
		luaL_dostring(luaState, function.c_str());
		return false;
	}

	bodyShellLua = functionBody;
	return true;
}

float Kernel::Growth(float u)
{
	const int arguments_count = 3;
	const int returnvalues_count = 1;

	lua_getglobal(luaState, luaGrowthFuntionName);
	lua_pushnumber(luaState, u);
	lua_pushnumber(luaState, mu);
	lua_pushnumber(luaState, sigma);

	if (lua_pcall(luaState, arguments_count, returnvalues_count, 0) != LUA_OK)
	{
		std::cerr << "Growth couldn't be evaluated with args u = " << u << ", mu = " << mu << ", sigma = " << sigma << std::endl;
		return 0.f;
	}

	lua_Number result = lua_tonumber(luaState, -1);
	lua_pop(luaState, 1);

	return static_cast<float>(result);
}

float Kernel::Shell(float r)
{
	const int arguments_count = 1;
	const int returnvalues_count = 1;

	lua_getglobal(luaState, luaShellFuntionName);
	lua_pushnumber(luaState, r);

	if (lua_pcall(luaState, arguments_count, returnvalues_count, 0) != LUA_OK)
	{
		std::cerr << "Shell couldn't be evaluated with args r = " << r << std::endl;
		return 0.f;
	}

	lua_Number result = lua_tonumber(luaState, -1);
	lua_pop(luaState, 1);

	return static_cast<float>(result);
}

void Kernel::InitLuaState()
{
	if (luaState != nullptr)
		return;

	luaState = luaL_newstate();
	luaL_openlibs(luaState);
	TryOverrideGrowth(bodyGrowthLua);
	TryOverrideShell(bodyShellLua);
}

void Kernel::CloseLuaState()
{
	lua_close(luaState);
}
