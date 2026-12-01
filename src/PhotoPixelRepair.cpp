#include "BestShotData.hpp"
#include <stdlib.h>
#include <string.h>

struct CapturedArgbPixel
{
    unsigned char blue, green, red, alpha;
};

#define ACCUMULATE_COLOR(pointer) \
    { \
        const CapturedArgbPixel *neighbor = (pointer); \
        if (neighbor->alpha) \
        { \
            red += neighbor->red; green += neighbor->green; blue += neighbor->blue; \
            ++colors; \
        } \
    }

#define ACCUMULATE_EDGE(pointer) \
    { \
        const CapturedArgbPixel *neighbor = (pointer); \
        alpha += neighbor->alpha; \
        if (neighbor->alpha) \
        { \
            red += neighbor->red; green += neighbor->green; blue += neighbor->blue; \
            ++colors; \
        } \
        ++neighbors; \
    }

void __stdcall FixBestShotEdges(unsigned char *pixels, BestShotRecordView *record, int stride)
{
    void *copy = malloc(record->height * record->componentCount * stride);
    memcpy(copy, pixels, record->height * record->componentCount * stride);
    if (record->componentCount == 4)
    {
        const CapturedArgbPixel *source = static_cast<const CapturedArgbPixel *>(copy);
        CapturedArgbPixel *destination = reinterpret_cast<CapturedArgbPixel *>(pixels);
        for (int row = 0; row < record->height; ++row)
        {
            for (int column = 0; column < record->width; ++column)
            {
                if (!source->alpha)
                {
                    unsigned int red = 0, green = 0, blue = 0;
                    unsigned int colors = 0, alpha = 0, neighbors = 0;
                    if (column != 0) ACCUMULATE_EDGE(source - 1);
                    if (column != record->width - 1) ACCUMULATE_EDGE(source + 1);
                    if (row != 0) ACCUMULATE_EDGE(source - stride);
                    if (row != record->height - 1) ACCUMULATE_EDGE(source + stride);
                    if (neighbors)
                    {
                        unsigned int average = alpha / neighbors;
                        unsigned int expanded = average + average / 2;
                        destination->alpha = static_cast<unsigned char>(expanded);
                        if (expanded)
                        {
                            if (!colors)
                                destination->red = destination->green = destination->blue = 255;
                            else
                            {
                                destination->red = static_cast<unsigned char>(red / colors);
                                destination->green = static_cast<unsigned char>(green / colors);
                                destination->blue = static_cast<unsigned char>(blue / colors);
                            }
                        }
                    }
                }
                else if (source->alpha == 254)
                {
                    unsigned int red = 0, green = 0, blue = 0, colors = 0;
                    if (column != 0) ACCUMULATE_COLOR(source - 1);
                    if (column != record->width - 1) ACCUMULATE_COLOR(source + 1);
                    if (row != 0) ACCUMULATE_COLOR(source - stride);
                    // The native lower-alpha test uses width, while RGB uses stride.
                    if (row != record->height - 1 && (source + record->width)->alpha)
                    {
                        red += (source + stride)->red;
                        green += (source + stride)->green;
                        blue += (source + stride)->blue;
                        ++colors;
                    }
                    if (colors)
                    {
                        destination->red = static_cast<unsigned char>(red / colors);
                        destination->green = static_cast<unsigned char>(green / colors);
                        destination->blue = static_cast<unsigned char>(blue / colors);
                    }
                }
                ++source;
                ++destination;
            }
            source += stride - record->width;
            destination += stride - record->width;
        }
    }
    if (copy) free(copy);
}

#undef ACCUMULATE_COLOR
#undef ACCUMULATE_EDGE
