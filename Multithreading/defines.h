#ifndef DEFINES_H
#define DEFINES_H

constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;

constexpr int CHUNK_SIZE = 64;
constexpr int GRID_WIDTH = CHUNK_SIZE * 8;
constexpr int GRID_HEIGHT = CHUNK_SIZE * 8;

struct Pixel
{
    float r, g, b, a;
};

#endif