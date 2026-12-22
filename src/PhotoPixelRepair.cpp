#include "PhotoPixelRepair.hpp"
#include <stdlib.h>
#include <string.h>

struct CapturedArgbPixel
{
    unsigned char blue, green, red, alpha;
};

#define ACCUMULATE_COLOR(offset) \
    { \
        if (source[offset].alpha) \
        { \
            red += source[offset].red; green += source[offset].green; blue += source[offset].blue; \
            ++colors; \
        } \
    }

#define ACCUMULATE_EDGE(offset) \
    { \
        alpha += source[offset].alpha; \
        if (source[offset].alpha) \
        { \
            red += source[offset].red; green += source[offset].green; blue += source[offset].blue; \
            ++colors; \
        } \
        ++neighbors; \
    }

void __stdcall FixBestShotEdges(unsigned char *pixels, PhotoFileHeaderView *header, int stride)
{
    void *copy = malloc(header->height * header->bytesPerPixel * stride);
    memcpy(copy, pixels, header->height * header->bytesPerPixel * stride);
    if (header->bytesPerPixel == 4)
    {
        CapturedArgbPixel *destination = reinterpret_cast<CapturedArgbPixel *>(pixels);
        const CapturedArgbPixel *source = static_cast<const CapturedArgbPixel *>(copy);
        for (int row = 0; row < header->height; ++row)
        {
            for (int column = 0; column < header->width; ++column)
            {
                if (!source->alpha)
                {
                    int red, green, blue, colors, neighbors, alpha;
                    alpha = neighbors = colors = 0;
                    red = green = blue = 0;
                    if (column != 0) ACCUMULATE_EDGE(-1);
                    if (column != header->width - 1) ACCUMULATE_EDGE(1);
                    if (row != 0) ACCUMULATE_EDGE(-stride);
                    if (row != header->height - 1) ACCUMULATE_EDGE(stride);
                    if (neighbors > 0)
                    {
                        alpha /= neighbors;
                        alpha += alpha / 2;
                        destination->alpha = static_cast<unsigned char>(alpha);
                        if (alpha)
                        {
                            if (colors)
                            {
                                red /= colors;
                                green /= colors;
                                blue /= colors;
                            }
                            else
                                red = green = blue = 255;
                            destination->red = static_cast<unsigned char>(red);
                            destination->green = static_cast<unsigned char>(green);
                            destination->blue = static_cast<unsigned char>(blue);
                        }
                    }
                }
                else if (source->alpha == 254)
                {
                    int blue = 0, green = 0, red = 0, colors = 0;
                    if (column != 0) ACCUMULATE_COLOR(-1);
                    if (column != header->width - 1) ACCUMULATE_COLOR(1);
                    if (row != 0) ACCUMULATE_COLOR(-stride);
                    // The native lower-alpha test uses width, while RGB uses stride.
                    if (row != header->height - 1 && (source + header->width)->alpha)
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
            source += stride - header->width;
            destination += stride - header->width;
        }
    }
    if (copy) free(copy);
}

#undef ACCUMULATE_COLOR
#undef ACCUMULATE_EDGE

void __stdcall RepairStoredBestShotEdges(BestShotRecordView *record)
{
    FixBestShotEdges(record->pixels, &record->header, record->header.width);
}
