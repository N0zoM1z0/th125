#pragma once
#include "CurvedLaserCapture.hpp"

struct CurvedLaserActionRecord
{
    CurvedLaserActionRecord *next;
    unsigned int unknown004;
    float startFrame, endFrame;
    unsigned int flags;
    CameraVector direction, origin;
    float angle, speed, unknown034, unknown038;
};

struct CurvedLaserPointMotionView
{
    LaserCapturePosition position;
    BulletVectorView direction;
    float angle, speed;
};

typedef char CurvedActionRecordSize[(sizeof(CurvedLaserActionRecord) == 0x3c) ? 1 : -1];
typedef char CurvedActionDirectionOffset[(offsetof(CurvedLaserActionRecord, direction) == 0x14) ? 1 : -1];
typedef char CurvedActionAngleOffset[(offsetof(CurvedLaserActionRecord, angle) == 0x2c) ? 1 : -1];
typedef char CurvedPointMotionSize[(sizeof(CurvedLaserPointMotionView) == 0x20) ? 1 : -1];
typedef char CurvedPointAngleOffset[(offsetof(CurvedLaserPointMotionView, angle) == 0x18) ? 1 : -1];

void __stdcall EvaluateCurvedLaserPoint(CurvedLaserActionRecord *actions,
    float *angle, float *speed, CurvedLaserPointMotionView *point,
    const CurvedLaserPointMotionView *previous, float previousSpeed, float previousAngle,
    float frame, int index);
