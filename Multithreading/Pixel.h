#ifndef PIXEL_H
#define PIXEL_H

struct Pixel
{
    float r = 0, g = 0, b = 0, a = 1;

    Pixel() = default;

    Pixel(float _r, float _g, float _b);
     
    Pixel Add(Pixel const& other) const;
    Pixel Sub(Pixel const& other) const;
    Pixel Mul(float value) const;
};

#endif