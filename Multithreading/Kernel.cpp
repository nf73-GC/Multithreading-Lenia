#include "Kernel.h"

std::vector<std::vector<float>> Kernel::K = {};

int Kernel::influence_range = 8;
std::vector<float> Kernel::skeleton = { 1.f };

float Kernel::mu = 0.13f;
float Kernel::sigma = 0.013f;

float Kernel::inv_2_sigmasigma = 1.f / (2.f * sigma * sigma);

const char* Kernel::baseBodyGrowthLua = R"(
		local inv_2_sigmasigma = 1.0 / (2.0 * sigma * sigma)
		local umu = u - mu
		return -1.0 + 2.0 * math.exp(-(umu * umu) * inv_2_sigmasigma)
)";

const char* Kernel::baseBodyShellLua = R"(
		return math.exp(2.0 - (2.0 / ( 4.0 * r * (1.0 - r))))
)";

std::string Kernel::luaGrowthFuntionDeclaration = "function GrowthFunction(u, mu, sigma)";
std::string Kernel::luaShellFuntionDeclaration = "function ShellFunction(r)";

const char* Kernel::luaGrowthFuntionName = "GrowthFunction";
const char* Kernel::luaShellFuntionName = "ShellFunction";

bool Kernel::TryOverrideGrowth(const char* functionBody, lua_State* state)
{
	std::string function = luaGrowthFuntionDeclaration + std::string(functionBody) + std::string("end");
	if (luaL_dostring(state, function.c_str()) != LUA_OK)
	{
		lua_pop(state, 1);
		return false;
	}
	return true;
}

bool Kernel::TryOverrideShell(const char* functionBody, lua_State* state)
{
	std::string function = luaShellFuntionDeclaration + std::string(functionBody) + std::string("end");
	if (luaL_dostring(state, function.c_str()) != LUA_OK)
	{
		lua_pop(state, 1);
		return false;
	}
	return true;
}

float Kernel::Growth(float u, lua_State* state)
{
	const int arguments_count = 3;
	const int returnvalues_count = 1;

	lua_getglobal(state, luaGrowthFuntionName);
	lua_pushnumber(state, u);
	lua_pushnumber(state, mu);
	lua_pushnumber(state, sigma);

	lua_pcall(state, arguments_count, returnvalues_count, 0);
	lua_Number result = lua_tonumber(state, -1);
	lua_pop(state, 1);

	return static_cast<float>(result);
}

float Kernel::Shell(float r, lua_State* state)
{
	const int arguments_count = 1;
	const int returnvalues_count = 1;

	lua_getglobal(state, luaShellFuntionName);
	lua_pushnumber(state, r);

	lua_pcall(state, arguments_count, returnvalues_count, 0);
	lua_Number result = lua_tonumber(state, -1);
	lua_pop(state, 1);

	return static_cast<float>(result);
}

lua_State* Kernel::GetLuaState()
{
	lua_State* state = luaL_newstate();
	luaL_openlibs(state);
	TryOverrideGrowth(baseBodyGrowthLua, state);
	TryOverrideShell(baseBodyShellLua, state);
	return state;
}

void Kernel::CloseLuaState(lua_State* state)
{
	lua_close(state);
}
