#ifndef PIXEL_H
#define PIXEL_H

#include <stdint.h>

struct Pixel
{
    uint8_t r = 0, g = 0, b = 0;

    Pixel() = default;

    Pixel(uint8_t _r, uint8_t _g, uint8_t _b);
     
    Pixel Add(Pixel const& other) const;
    Pixel Sub(Pixel const& other) const;
    Pixel Mul(float value) const;

    static Pixel Interpolate(Pixel const& a, Pixel const& b, float ratio = 0.5f);
};

#endif