#ifndef DEFINES_H
#define DEFINES_H

#include <stdint.h>

//The simulation speed (Update(FIXED_DT) will be called at every X seconds)
constexpr float TARGET_FRAME_RATE = 1.f / 480.f;

constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;

constexpr int CHUNK_SIZE = 16;
constexpr int GRID_WIDTH = 1024;
constexpr int GRID_HEIGHT = GRID_WIDTH;

constexpr uint64_t GRID_SIZE = (uint64_t)(GRID_WIDTH * GRID_HEIGHT);

#endif