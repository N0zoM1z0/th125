#pragma once

#include "AnimationTexture.hpp"

struct AnimationPixelSums
{
    unsigned int red, green, blue;
};
struct AnimationArgbPixel
{
    unsigned char blue, green, red, alpha;
};
union AnimationPixel16
{
    unsigned short value;
    struct
    {
        unsigned short blue : 5;
        unsigned short green : 5;
        unsigned short red : 5;
        unsigned short alpha : 1;
    } a1;
    struct
    {
        unsigned short blue : 4;
        unsigned short green : 4;
        unsigned short red : 4;
        unsigned short alpha : 4;
    } a4;
    struct
    {
        unsigned short blue : 2;
        unsigned short green : 3;
        unsigned short red : 3;
        unsigned short alpha : 8;
    } a8;
};

typedef char AnimationPixel16Size[(sizeof(AnimationPixel16) == 2) ? 1 : -1];

unsigned int __stdcall ResolveAnimationTextureFormat(unsigned int index);

// Native transparent-pixel processing inlines these four neighbor sums.
// Separate physical out-of-line copies are reviewed independently.
inline void __stdcall AccumulateAnimationArgbPixel(AnimationPixelSums *sums,
    const AnimationArgbPixel *pixel, unsigned int *count)
{
    if (pixel->alpha)
    {
        sums->red += pixel->red;
        sums->green += pixel->green;
        sums->blue += pixel->blue;
        ++*count;
    }
}

inline void __stdcall AccumulateAnimationA1Pixel(AnimationPixelSums *sums,
    const AnimationPixel16 *pixel, unsigned int *count)
{
    if (pixel->a1.alpha)
    {
        sums->red += pixel->a1.red;
        sums->green += pixel->a1.green;
        sums->blue += pixel->a1.blue;
        ++*count;
    }
}

inline void __stdcall AccumulateAnimationA4Pixel(AnimationPixelSums *sums,
    const AnimationPixel16 *pixel, unsigned int *count)
{
    if (pixel->a4.alpha)
    {
        sums->red += pixel->a4.red;
        sums->green += pixel->a4.green;
        sums->blue += pixel->a4.blue;
        ++*count;
    }
}

inline void __stdcall AccumulateAnimationA8Pixel(AnimationPixelSums *sums,
    const AnimationPixel16 *pixel, unsigned int *count)
{
    if (pixel->a8.alpha)
    {
        sums->red += pixel->a8.red;
        sums->green += pixel->a8.green;
        sums->blue += pixel->a8.blue;
        ++*count;
    }
}
