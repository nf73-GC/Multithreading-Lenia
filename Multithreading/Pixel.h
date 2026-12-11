#ifndef PIXEL_H
#define PIXEL_H

#include <stdint.h>

struct Pixel
{
    uint16_t color = 0;

    Pixel() = default;

    Pixel(uint16_t _color);
    Pixel(uint8_t _r, uint8_t _g, uint8_t _b);
     
    static Pixel Interpolate(Pixel const& a, Pixel const& b, float ratio = 0.5f);
};

#endif