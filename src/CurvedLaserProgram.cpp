#include "CurvedLaserProgram.hpp"
#include "CurvedLaserMotion.hpp"
#include "LaserRibbonVector.hpp"
#include "BulletTransform.hpp"
#include "BulletSoundQueue.hpp"
#include "LaserManagerLifecycle.hpp"
#include "PlayerCameraUpdate.hpp"
#include "StageTween.hpp"
#include <new>
#include <string.h>

void __stdcall EvaluateCurvedLaserFirstPoint(CurvedLaserActionRecord *action,
    CurvedLaserPointMotionView *point, float *speed, float *angle, float frame);

namespace
{
struct ProgramLaserVtable
{
    void *otherMethods[5];
    int (__thiscall *transition)(CurvedLaserProgramView *, int, int);
};

struct CurvedProgramMotion
{
    const ProgramLaserVtable *vtable;
    unsigned char unknown004[8];
    int state;
    unsigned char unknown010[0x50 - 0x10];
    CameraVector origin;
    CameraVector velocity;
    float angle, length, width, speed;
    unsigned char unknown078[8];
    unsigned int id;
    StageTimerView decelerationTime;
    unsigned char unknown098[0x10];
    float decelerationZ;
    unsigned char unknown0ac[0xc];
    StageTimerView vectorTime;
    float vectorMagnitude, vectorAngle;
    LaserRibbonVectorView vectorAcceleration;
    int vectorDuration;
    unsigned char unknown0e4[8];
    StageTimerView polarTime;
    float speedDelta, angleDelta;
    unsigned char unknown108[0xc];
    int polarDuration;
    unsigned char unknown118[8];
    StageTimerView directionTime;
    float directionSpeed, directionAngle;
    unsigned char unknown13c[0xc];
    int directionInterval, directionRepeat, directionCompleted;
    unsigned char unknown154[0x14];
    float bounceSpeed;
    unsigned char unknown16c[0x10];
    int bouncesCompleted, bouncesRemaining;
    unsigned int bounceFlags;
    StageTimerView waitTime;
    unsigned char unknown19c[0x20];
    StageTimerView boundaryTime;
    unsigned char unknown1d0[0x2f4 - 0x1d0];
    StageTimerView pauseTime;
    unsigned char unknown308[0x31c - 0x308];
    int pauseValue;
    unsigned char unknown320[0x42c - 0x320];
    int cursor;
    unsigned int activeActions;
    unsigned char unknown434[0x18];
    int protection;
};

struct CurvedProgramSettings
{
    unsigned char unknown000[0x47c];
    BulletTransformRecord commands[18];
    int spawnSound, transformSound;
};

typedef char CurvedProgramPauseOffset[(offsetof(CurvedProgramMotion, pauseTime) == 0x2f4 && offsetof(CurvedProgramMotion, pauseValue) == 0x31c) ? 1 : -1];
typedef char CurvedProgramCursorOffset[(offsetof(CurvedProgramMotion, cursor) == 0x42c && offsetof(CurvedProgramMotion, protection) == 0x44c) ? 1 : -1];
typedef char CurvedProgramConfigOffset[(offsetof(CurvedProgramSettings, commands) == 0x47c) ? 1 : -1];

__forceinline void SetActionFrame(StageTimerView &timer, int frame)
{
    if (!(timer.flags & 1))
    {
        timer.fraction = 0.0f;
        timer.current = 0;
        timer.previous = -999999;
        timer.scale = &g_AnimationTimeScale;
        timer.flags |= 1;
    }
    timer.current = frame;
    timer.previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    timer.fraction = static_cast<float>(frame);
}

__forceinline void ResetActionFrame(StageTimerView &timer)
{
    if (!(timer.flags & 1))
    {
        timer.fraction = 0.0f;
        timer.current = 0;
        timer.previous = -999999;
        timer.scale = &g_AnimationTimeScale;
        timer.flags |= 1;
    }
    timer.fraction = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}

// Extend the action track: the old tail ends and the new record starts at frame.
CurvedLaserActionRecord *AppendCurvedLaserAction(CurvedLaserCaptureView *laser, float frame)
{
    CurvedLaserActionRecord *tail =
        reinterpret_cast<CurvedLaserActionRecord *>(&laser->actions);
    while (tail->next) tail = tail->next;
    tail->next = static_cast<CurvedLaserActionRecord *>(
        ::operator new(sizeof(CurvedLaserActionRecord)));
    tail->next->startFrame = tail->endFrame = frame;
    tail->next->next = 0;
    tail->next->unknown004 = reinterpret_cast<unsigned int>(tail);
    return tail->next;
}

__forceinline void SolveActionStart(CurvedLaserActionRecord &record)
{
    CurvedLaserActionRecord *previous =
        reinterpret_cast<CurvedLaserActionRecord *>(record.unknown004);
    EvaluateCurvedLaserFirstPoint(previous,
        reinterpret_cast<CurvedLaserPointMotionView *>(&record.origin),
        &record.speed, &record.angle, previous->endFrame);
    record.origin.z = 0.0f;
    reinterpret_cast<LaserRibbonVectorView &>(record.direction).FromAngleMagnitude(
        record.angle, 1.0f);
    record.direction.z = 0.0f;
}

}

// Dispatch the eighteen queued records. Motion actions extend the curve's
// action track; the remaining kinds mirror the straight laser's program.
void CurvedLaserProgramView::AdvanceProgram()
{
    CurvedProgramMotion &motion = *reinterpret_cast<CurvedProgramMotion *>(&base);
    CurvedProgramSettings &settings = *reinterpret_cast<CurvedProgramSettings *>(this);
    CurvedLaserActionRecord *record;
    while (motion.cursor < 18)
    {
        int index = motion.cursor;
        BulletTransformRecord *command = &settings.commands[index];
        const unsigned int &kind = command->kind;
        if (!kind || (!command->allowWhileActive && motion.activeActions) ||
            (kind & motion.activeActions))
            return;
        if (kind == 0x80000000u)
        {
            motion.cursor = index + 1;
            continue;
        }
        switch (kind)
        {
        case 1:
            motion.activeActions |= 1;
            SetStageTimer(&motion.decelerationTime, 0);
            motion.decelerationZ = 0.0f;
            break;
        case 4:
            record = AppendCurvedLaserAction(this, static_cast<float>(command->argument1));
            record->flags = 1;
        solveAction:
        {
            SolveActionStart(*record);
            record->unknown034 = command->value0;
            record->unknown038 = command->value1;
            const int duration = command->argument0;
            if (duration >= 0)
            {
                record->endFrame = static_cast<float>(command->argument1) + duration;
                CurvedLaserActionRecord *rest = AppendCurvedLaserAction(this, record->endFrame);
                rest->flags = 0;
                SolveActionStart(*rest);
                rest->endFrame = 999999.0f;
            }
            else record->endFrame = 999999.0f;
            break;
        }
        case 8:
            record = AppendCurvedLaserAction(this, static_cast<float>(command->argument1));
            record->flags = 2;
            goto solveAction;
        case 0x10:
        case 0x20:
        case 0x40:
            motion.activeActions |= kind;
            motion.directionAngle = command->value0;
            motion.directionSpeed = command->value1 > -999.0 ? command->value1 : motion.speed;
            ResetActionFrame(motion.directionTime);
            motion.directionInterval = command->argument0;
            motion.directionRepeat = command->argument1;
            motion.directionCompleted = 0;
            break;
        case 0x100:
            if (command->argument0 > 0)
            {
                motion.activeActions |= kind;
                if (command->value0 >= 0.0f)
                    motion.bounceSpeed = command->value0;
                else
                    motion.bounceSpeed = motion.speed;
                --command->argument0;
                motion.bouncesRemaining = command->argument0;
                motion.bouncesCompleted = 0;
                motion.bounceFlags = command->argument1;
            }
            break;
        case 0x200:
            motion.protection = command->argument0;
            break;
        case 0x400:
            motion.activeActions |= kind;
            SetStageTimer(&motion.pauseTime, command->argument0);
            motion.pauseValue = command->argument1;
            break;
        case 0x800:
        {
            int script = g_BulletSprites[command->argument0].script + command->argument1;
            AnimationDocumentView *document = g_PlayerCameraLaserScore->document;
            ResetCreatedAnimationVm(&body);
            unsigned char *vm = reinterpret_cast<unsigned char *>(&body);
            vm[0x4a5] = 16;
            vm[0x4a4] = 16;
            InitializeDocumentAnimation(&body, document, script);
            break;
        }
        case 0x1000:
            motion.activeActions |= kind;
            SetStageTimer(&motion.waitTime, command->argument0);
            break;
        case 0x2000:
            motion.state = 3;
            break;
        case 0x4000:
            PlayPositionedBulletSound(command->argument0, motion.origin.x);
            break;
        case 0x20000:
            motion.activeActions |= kind;
            SetStageTimer(&motion.boundaryTime, command->argument0);
            break;
        case 0x40000:
            motion.activeActions |= kind;
            SetActionFrame(motion.boundaryTime, command->argument0);
            break;
        case 0x80000:
        {
            BulletSpawnPattern pattern;
            LaserRibbonVectorView &tip = reinterpret_cast<LaserRibbonVectorView &>(pattern.position);
            tip.FromAngleMagnitude(motion.angle, motion.length);
            tip.x = motion.origin.x + tip.x;
            tip.y = motion.origin.y + tip.y;
            tip.z = 0.0f;
            unsigned int packed = static_cast<unsigned int>(command->argument0);
            const unsigned int chain = command->argument0 & 0x80000000u;
            const unsigned char *packedFields = reinterpret_cast<const unsigned char *>(&command->argument0);
            pattern.aimMode = static_cast<unsigned short>((packed >> 24) & 0x7f);
            pattern.type = packedFields[2];
            pattern.color = packedFields[1];
            pattern.speed1 = command->value0;
            pattern.speed2 = command->value1;
            pattern.transformStartIndex = packed & 0xff;
            pattern.count1 = static_cast<short>(command->argument1);
            ++command;
            ++motion.cursor;
            pattern.angle = command->value0;
            pattern.angleStep = command->value1;
            pattern.count2 = static_cast<short>(command->argument0);
            pattern.flags = command->argument1;
            memcpy(pattern.transforms, settings.commands, sizeof(pattern.transforms));
            SpawnBulletPattern(&pattern);
            ++motion.cursor;
            if (!chain) continue;
            motion.vtable->transition(this, 0, 0);
            break;
        }
        case 0x200000:
            motion.id = command->argument0;
            motion.cursor = index + 1;
            continue;
        case 0x400000:
            motion.cursor = command->argument0;
            continue;
        case 0x10000000:
        {
            CreatedAnimationVmView *visual = &body;
            if (command->argument0)
                visual->flags = (visual->flags & ~0xc0u) | 0x20u;
            else
                visual->flags &= ~0xe0u;
            break;
        }
        default:
            break;
        }
        ++motion.cursor;
    }
}
