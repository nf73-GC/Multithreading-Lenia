#include <iostream>
#include "GameManager.h"

int main()
{
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);

    const char* script = R"(
        function add_2_numbers(value_1, value_2)
            return value_1 + value_2
        end
    )";

    if (luaL_dostring(L, script) != LUA_OK)
    {
        std::string error = lua_tostring(L, -1);
        lua_pop(L, 1); 
        lua_close(L);
        throw std::runtime_error("Lua compilation failed: " + error);
    }

    lua_getglobal(L, "add_2_numbers");  
    lua_pushnumber(L, 55); 
    lua_pushnumber(L, 17);
    const int arguments_count = 2; 
    const int returnvalues_count = 1;
    lua_pcall(L, arguments_count, returnvalues_count, 0); 
    lua_Number result = lua_tonumber(L, -1);

    // if (luaL_dostring(L, "return math.exp(2.0 - (2.0 / (4.0 * r * (1.0 - r))))") == LUA_OK) {
    //     int numReturns = lua_gettop(L) - top;
    //     if (numReturns > 1)
    //         throw std::runtime_error("should only return one value");
    //     if (!lua_isnumber(L, -1))
    //         throw std::runtime_error("should only return number");
    // 
    //     float val1 = lua_tonumber(L, top + 1);
    //     std::cout << "result : " << val1 << std::endl;
    //     lua_pop(L, 1);
    // }
    // else {
    //     const char* error = lua_tostring(L, -1);
    //     fprintf(stderr, "Lua error: %s\n", error);
    //     lua_pop(L, 1);
    // }
    // GameManager::Get()->Run();

    lua_close(L);
    return 0;
}