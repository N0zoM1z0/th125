#pragma once
#include "CurvedLaserCapture.hpp"

struct LineLaserConfigView
{
    unsigned char data[0x1e8];

    explicit LineLaserConfigView(LaserDataCaptureView &owner);
};
struct LineLaserView
{
    LaserDataCaptureView base;
    LineLaserConfigView config;
    CreatedAnimationVmView body, head;

    LineLaserView();
};
struct InfiniteLaserConfigView
{
    unsigned char unknown000[0x2c];
    float default02c;
    unsigned char unknown030[0x208 - 0x30];

    explicit InfiniteLaserConfigView(LaserDataCaptureView &owner);
};
struct InfiniteLaserView
{
    LaserDataCaptureView base;
    InfiniteLaserConfigView config;
    unsigned char unknown65c[4];
    CreatedAnimationVmView body, head;

    InfiniteLaserView();
};
