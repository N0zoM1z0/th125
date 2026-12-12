#include "LineLaserProgram.hpp"
#include "LaserRibbonVector.hpp"
#include "BulletTransform.hpp"
#include "PlayerCameraUpdate.hpp"
#include "StageTween.hpp"
#include <string.h>

namespace
{
struct ProgramLaserVtable
{
    void *otherMethods[5];
    int (__thiscall *transition)(LineLaserProgramView *, int, int);
};

struct LineProgramMotion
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
    unsigned char unknown1d0[0x42c - 0x1d0];
    int cursor;
    unsigned int activeActions;
    unsigned char unknown434[0x18];
    int protection;
};

struct LineProgramSettings
{
    unsigned char unknown000[0x484];
    BulletTransformRecord commands[18];
    int spawnSound, transformSound;
};

typedef char LineProgramVectorOffset[(offsetof(LineProgramMotion, vectorTime) == 0xb8 && offsetof(LineProgramMotion, vectorAcceleration) == 0xd4) ? 1 : -1];
typedef char LineProgramPolarOffset[(offsetof(LineProgramMotion, polarTime) == 0xec && offsetof(LineProgramMotion, polarDuration) == 0x114) ? 1 : -1];
typedef char LineProgramDirectionOffset[(offsetof(LineProgramMotion, directionTime) == 0x120 && offsetof(LineProgramMotion, directionCompleted) == 0x150) ? 1 : -1];
typedef char LineProgramBounceOffset[(offsetof(LineProgramMotion, bounceSpeed) == 0x168 && offsetof(LineProgramMotion, bounceFlags) == 0x184) ? 1 : -1];
typedef char LineProgramWaitOffset[(offsetof(LineProgramMotion, waitTime) == 0x188 && offsetof(LineProgramMotion, boundaryTime) == 0x1bc) ? 1 : -1];
typedef char LineProgramCursorOffset[(offsetof(LineProgramMotion, cursor) == 0x42c && offsetof(LineProgramMotion, protection) == 0x44c) ? 1 : -1];
typedef char LineProgramConfigSize[(sizeof(LineProgramSettings) == 0x63c && offsetof(LineProgramSettings, commands) == 0x484 && offsetof(LineProgramSettings, transformSound) == 0x638) ? 1 : -1];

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
}

// Dispatch the eighteen queued transform records. Concurrent records may
// start while another action is running; a blocking record waits for the
// active controls to finish. Branch and emission records own cursor changes.
void LineLaserProgramView::AdvanceProgram()
{
    LineProgramMotion &motion = *reinterpret_cast<LineProgramMotion *>(&base);
    LineProgramSettings &settings = *reinterpret_cast<LineProgramSettings *>(this);
    while (motion.cursor < 18)
    {
        int index = motion.cursor;
        BulletTransformRecord *command = &settings.commands[index];
        const unsigned int &kind = settings.commands[index].kind;
        if (!kind || (!command->allowWhileActive && motion.activeActions))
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
            ++motion.cursor;
            motion.decelerationZ = 0.0f;
            continue;
        case 4:
        {
            motion.activeActions |= 4;
            motion.vectorMagnitude = command->value0;
            float angle;
            if (command->value1 <= -990.0) angle = motion.angle;
            else if (command->value1 >= 990.0) angle = PlayerCameraAngleTowardPlayer(&motion.origin);
            else angle = command->value1;
            motion.vectorAngle = angle;
            SetStageTimer(&motion.vectorTime, 0);
            motion.vectorDuration = command->argument0;
            motion.vectorAcceleration.FromAngleMagnitude(motion.vectorAngle, motion.vectorMagnitude);
            if (motion.cursor && settings.transformSound >= 0)
                g_BulletSoundPlayer.Play(settings.transformSound);
            break;
        }
        case 8:
            motion.activeActions |= 8;
            motion.speedDelta = command->value0;
            motion.angleDelta = command->value1;
            SetStageTimer(&motion.polarTime, 0);
            motion.polarDuration = command->argument0;
            if (motion.cursor && settings.transformSound >= 0)
                g_BulletSoundPlayer.Play(settings.transformSound);
            break;
        case 0x10:
        case 0x20:
        case 0x40:
            motion.activeActions |= kind;
            motion.directionAngle = command->value0;
            motion.directionSpeed = command->value1 > -999.0 ? command->value1 : motion.speed;
            ResetActionFrame(motion.directionTime);
            motion.directionInterval = command->argument0;
            motion.directionRepeat = command->argument1;
            ++motion.cursor;
            motion.directionCompleted = 0;
            continue;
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
                ++motion.cursor;
                motion.bounceFlags = command->argument1;
                continue;
            }
            break;
        case 0x200:
            motion.protection = command->argument0;
            break;
        case 0x800:
        {
            int script = g_BulletSprites[command->argument0].script + command->argument1;
            AnimationDocumentView *document = g_BulletManager->document;
            ResetCreatedAnimationVm(&body);
            unsigned char *vm = reinterpret_cast<unsigned char *>(&body);
            vm[0x4a5] = 16;
            vm[0x4a4] = 16;
            InitializeDocumentAnimation(&body, document, script);
            break;
        }
        case 0x1000:
            motion.activeActions |= kind;
            SetActionFrame(motion.waitTime, command->argument0);
            break;
        case 0x2000:
            ++motion.cursor;
            motion.state = 3;
            continue;
        case 0x4000:
            PlayPositionedBulletSound(command->argument0, motion.origin.x);
            break;
        case 0x20000:
            motion.activeActions |= kind;
            SetStageTimer(&motion.boundaryTime, command->argument0);
            ++motion.cursor;
            continue;
        case 0x40000:
            motion.activeActions |= kind;
            SetStageTimer(&motion.boundaryTime, command->argument0);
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
            const unsigned char *packedFields = reinterpret_cast<const unsigned char *>(&command->argument0);
            pattern.aimMode = static_cast<unsigned short>((packed >> 24) & 0x7f);
            pattern.transformStartIndex = packed & 0xff;
            pattern.speed1 = command->value0;
            pattern.speed2 = command->value1;
            pattern.type = packedFields[2];
            pattern.color = packedFields[1];
            ++command;
            ++motion.cursor;
            pattern.angle = command->value0;
            pattern.angleStep = command->value1;
            pattern.count1 = static_cast<short>(command->argument1);
            pattern.count2 = static_cast<short>(command->argument0);
            pattern.flags = command->argument1;
            memcpy(pattern.transforms, settings.commands, sizeof(pattern.transforms));
            SpawnBulletPattern(&pattern);
            ++motion.cursor;
            if ((packed & 0x80000000u) == 0) continue;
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
            if (command->argument0)
                body.flags = (body.flags & ~0xc0u) | 0x20u;
            else
                body.flags &= ~0xe0u;
            break;
        default:
            break;
        }
        ++motion.cursor;
    }
}
