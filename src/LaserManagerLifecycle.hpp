#pragma once
#include "CurvedLaserCapture.hpp"
#include "CallbackTask.hpp"

struct PlayerCameraLaserScoreView
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    LaserDataCaptureView sentinel;
    LaserDataCaptureView *tail;
    int count;
    unsigned int nextId;
    CameraVector photoCenter, photoExtent;
    AnimationDocumentView *document;
    int photoPoints;
    unsigned char unknown490[4];

    PlayerCameraLaserScoreView();
    ~PlayerCameraLaserScoreView();
};

extern PlayerCameraLaserScoreView *g_PlayerCameraLaserScore;

int __stdcall InitializeLaserManager(PlayerCameraLaserScoreView *manager);
PlayerCameraLaserScoreView *CreateLaserManager();

typedef char LaserManagerSize[(sizeof(PlayerCameraLaserScoreView) == 0x494) ? 1 : -1];
typedef char LaserManagerHeadOffset[(offsetof(PlayerCameraLaserScoreView, sentinel) +
    offsetof(LaserDataCaptureView, next) == 0x18) ? 1 : -1];
typedef char LaserManagerTailOffset[(offsetof(PlayerCameraLaserScoreView, tail) == 0x464) ? 1 : -1];
typedef char LaserManagerIdOffset[(offsetof(PlayerCameraLaserScoreView, nextId) == 0x46c) ? 1 : -1];
typedef char LaserManagerCenterOffset[(offsetof(PlayerCameraLaserScoreView, photoCenter) == 0x470) ? 1 : -1];
typedef char LaserManagerDocumentOffset[(offsetof(PlayerCameraLaserScoreView, document) == 0x488) ? 1 : -1];
typedef char LaserManagerPointsOffset[(offsetof(PlayerCameraLaserScoreView, photoPoints) == 0x48c) ? 1 : -1];
