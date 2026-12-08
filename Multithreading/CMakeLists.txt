cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 20)
 
project(Multithreading)

include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG main
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3)

add_executable(${PROJECT_NAME} "main.cpp" "defines.h" "GameManager.cpp"  "GameManager.h" "Grid.h" "Kernel.h" "Grid.cpp" "PerlinNoise.cpp" "PerlinNoise.h" "Morton.h" "Task.cpp" "Worker.cpp" "TaskScheduler.cpp")

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()