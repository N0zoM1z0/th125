#pragma once
#include "CameraVector.hpp"

// The vtable shared by the laser classes: per-frame preparation, the photo
// capture test and nine action controls.
struct LaserVirtuals
{
    virtual void Prepare();
    virtual void Initialize(const void *settings);
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual int Capture(const CameraVector *, const CameraVector *, float, int, int);
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual int Control0();
    virtual int Control1();
    virtual int Control2();
    virtual int Control3();
    virtual int Control4();
    virtual int Control5();
    virtual int Control6();
    virtual int Control7();
    virtual int Control8();
    virtual void Slot50();
    virtual int Control9();
};
