#include "Kernel.h"

std::vector<std::vector<float>> Kernel::K = {};

int Kernel::influence_range = 8;
std::vector<float> Kernel::skeleton = { 1.f };

float Kernel::mu = 0.13f;
float Kernel::sigma = 0.013f;

float Kernel::inv_2_sigmasigma = 1.f / (2.f * sigma * sigma);

std::string Kernel::bodyGrowthLua = R"(
		local inv_2_sigmasigma = 1.0 / (2.0 * sigma * sigma)
		local umu = u - mu
		return -1.0 + 2.0 * math.exp(-(umu * umu) * inv_2_sigmasigma)
)";

std::string Kernel::bodyShellLua = R"(
		return math.exp(2.0 - (2.0 / ( 4.0 * r * (1.0 - r))))
)";

std::string Kernel::luaGrowthFuntionDeclaration = "function GrowthFunction(u, mu, sigma)";
std::string Kernel::luaShellFuntionDeclaration = "function ShellFunction(r)";

const char* Kernel::luaGrowthFuntionName = "GrowthFunction";
const char* Kernel::luaShellFuntionName = "ShellFunction";

std::unordered_map<std::thread::id, lua_State*> Kernel::luaStates;

bool Kernel::TryOverrideGrowth(const char* functionBody)
{
	std::string function = luaGrowthFuntionDeclaration + std::string(functionBody) + std::string("end");
	lua_State* state = GetLuaState();
	if (luaL_dostring(state, function.c_str()) != LUA_OK)
	{
		lua_pop(state, 1);
		return false;
	}

	for (auto& it : luaStates)
	{
		luaL_dostring(it.second, function.c_str());
	}

	return true;
}

bool Kernel::TryOverrideShell(const char* functionBody)
{
	std::string function = luaShellFuntionDeclaration + std::string(functionBody) + std::string("end");
	lua_State* state = GetLuaState();
	if (luaL_dostring(state, function.c_str()) != LUA_OK)
	{
		lua_pop(state, 1);
		return false;
	}

	for (auto& it : luaStates)
	{
		luaL_dostring(it.second, function.c_str());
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
	std::thread::id threadId = std::this_thread::get_id();
	auto it = luaStates.find(threadId);
	if (it == luaStates.end())
	{
		lua_State* state = luaL_newstate();
		luaL_openlibs(state);

		std::string functionGrowth = luaGrowthFuntionDeclaration + bodyGrowthLua + "end";
		std::string functionShell = luaShellFuntionDeclaration + bodyShellLua + "end";
		luaL_dostring(state, functionGrowth.c_str());
		luaL_dostring(state, functionShell.c_str());

		luaStates[threadId] = state;

		return state;
	}
	else
	{
		return it->second;
	}
}

void Kernel::CloseLuaStates()
{
	for (auto& it : luaStates)
	{
		lua_close(it.second);
	}
}
