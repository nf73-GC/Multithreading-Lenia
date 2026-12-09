#ifndef DEFINES_H
#define DEFINES_H

//One Physic Step in the simulation (Can modifiy the simulation itself)
constexpr float FIXED_DT = 1.f / 10.f;

//The simulation speed (Update(FIXED_DT) will be called at every X seconds)
constexpr float TARGET_FRAME_RATE = 1.f / 60.f;

constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;

constexpr int CHUNK_SIZE = 64;
constexpr int GRID_WIDTH = 256;
constexpr int GRID_HEIGHT = 256;

//Data for Growth Function
constexpr float MU = 0.13f;
constexpr float SIGMA = 0.013f;

constexpr uint64_t GRID_SIZE = (uint64_t)(GRID_WIDTH * GRID_HEIGHT);

struct Pixel
{
    float r = 0, g = 0, b = 0, a = 1;

    Pixel() = default;

    Pixel(float _r, float _g, float _b)
    {
        r = _r;
        g = _g;
        b = _b;
    }

    Pixel operator+=(Pixel const& other)
    {
        r += other.r;
        g += other.g;
        b += other.b;

        return *this;
    }

    Pixel operator-=(Pixel const& other)
    {
        r -= other.r;
        g -= other.g;
        b -= other.b;

        return *this;
    }

    Pixel operator*=(float other)
    {
        r *= other;
        g *= other;
        b *= other;

        return *this;
    }
};

inline Pixel operator+(Pixel left, Pixel const& right)
{
    return left += right;
}
inline Pixel operator-(Pixel left, Pixel const& right)
{
    return left -= right;
}
inline Pixel operator*(Pixel left, float value)
{
    return left *= value;
}

#endif