#pragma once
#include "AnimationCreation.hpp"
#include "LaserPlayfield.hpp"

// Physical layout used by capture and split; other laser slots are not modeled.
struct LaserDataCaptureView;
struct CurvedLaserCaptureView;
struct LaserActionView
{
    unsigned char data[0x3c];
};
struct CurvedLaserConfigView
{
    unsigned char unknown000[0x1a];
    short color;
    int pointCount;
    unsigned char unknown020[0x1d8 - 0x20];
    int sound;
    unsigned char unknown1dc[4];
    LaserActionView *actions;
    float startFrame;
};
struct CurvedLaserCaptureVtable
{
    void *slot0;
    void (__thiscall *initialize)(CurvedLaserCaptureView *, CurvedLaserConfigView *);
};
struct LaserMemberTimerView : StageTimerView
{
    LaserMemberTimerView() { flags &= ~1u; }
};
struct LaserTimedRecordView
{
    LaserMemberTimerView timer;
    unsigned char unknown014[0x20];
};
struct LaserDataCaptureView
{
    const CurvedLaserCaptureVtable *vtable;
    LaserDataCaptureView *previous, *next;
    unsigned char unknown00c[8];
    LaserMemberTimerView startup, timer028, age;
    unsigned char unknown050[0x7c - 0x50];
    unsigned char remove;
    unsigned char unknown07d[3];
    unsigned int id;
    LaserTimedRecordView timedRecords[18];
    unsigned char unknown42c[0xc];
    LaserMemberTimerView timer438;
    int captureGate;
    unsigned char unknown450[4];

    LaserDataCaptureView();
};
struct CurvedLaserCapturePointView
{
    LaserCapturePosition position;
    unsigned char unknown00c[0x20 - 0xc];
};
struct CurvedLaserCaptureView
{
    LaserDataCaptureView base;
    CurvedLaserConfigView config;
    // These VM lifetimes begin after the base constructor and config clear.
    unsigned long body[sizeof(CreatedAnimationVmView) / sizeof(unsigned long)];
    unsigned long head[sizeof(CreatedAnimationVmView) / sizeof(unsigned long)];
    CurvedLaserCapturePointView *points;
    void *vertices;
    LaserActionView actions;

    int Capture(const CameraVector *center, const CameraVector *extent,
        float angle, int rewards, int checkGate);
};
