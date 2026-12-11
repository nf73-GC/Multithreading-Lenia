#ifndef DEFINES_H
#define DEFINES_H

//One Physic Step in the simulation (Can modifiy the simulation itself)
constexpr float FIXED_DT = 1.f / 10.f;

//The simulation speed (Update(FIXED_DT) will be called at every X seconds)
constexpr float TARGET_FRAME_RATE = 1.f / 480.f;

constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;

constexpr int CHUNK_SIZE = 16;
constexpr int GRID_WIDTH = 1024;
constexpr int GRID_HEIGHT = GRID_WIDTH;

//Data for Growth Function
constexpr float MU = 0.13f;
constexpr float SIGMA = 0.013f;

constexpr float INV_TWO_SIGMASIGMA = 1.f / (2.f * SIGMA * SIGMA);

constexpr uint64_t GRID_SIZE = (uint64_t)(GRID_WIDTH * GRID_HEIGHT);

#endif