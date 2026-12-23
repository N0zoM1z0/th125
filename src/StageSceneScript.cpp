#include "StageSceneScript.hpp"
#include "StageSceneOverlay.hpp"
#include "StageSceneMesh.hpp"
#include "AnimationIdCollection.hpp"
#include "AnimationCreation.hpp"
#include "AngleMath.hpp"
#include "MainRuntime.hpp"
#include <math.h>
#include <new>

namespace
{
struct SceneScriptInstruction
{
    int frame;
    short opcode, byteSize;
    __forceinline int *Words() { return reinterpret_cast<int *>(this + 1); }
    __forceinline float *Values() { return reinterpret_cast<float *>(this + 1); }
};
struct StageScriptMachineView
{
    unsigned char unknown000[0x1c];
    unsigned char *scriptBase;
    unsigned char oscillator;
    unsigned char unknown021[3];
    StageTimerView oscillatorTime, scriptTime;
    SceneScriptInstruction *instruction;
    StageVectorTween targetTween, positionTween, upTween;
    StageFogTween fogTween;
};
struct StageScriptCameraOwner
{
    unsigned char unknown000[0x3664];
    StageOverlayCameraView camera;
};
struct StageScriptDistortionView
{
    unsigned char unknown000[0x3634];
    StageSceneMesh *mesh;
    float minimumRadius, radius;
    unsigned int unknown3640;
    float phaseX, phaseY;
    int mode;
};
struct StageScriptAnimationOwner
{
    unsigned char unknown000[0x1cc];
    CreatedAnimationVmView scriptVms[8];
};
struct StageScriptTextMetrics
{
    unsigned char unknown000[0x4a4];
    unsigned char height, width;
};
struct StageScriptRuntimeState
{
    unsigned char unknown000[0x9c0];
    unsigned int state;
};
typedef char ScriptMachineLayout[(offsetof(StageScriptMachineView, instruction)==0x4c &&
    offsetof(StageScriptMachineView, targetTween)==0x50 &&
    offsetof(StageScriptMachineView, positionTween)==0x9c &&
    offsetof(StageScriptMachineView, upTween)==0xe8 &&
    offsetof(StageScriptMachineView, fogTween)==0x134 &&
    sizeof(StageScriptMachineView)==0x1c0) ? 1 : -1];
typedef char ScriptDistortionLayout[(offsetof(StageScriptDistortionView, mesh)==0x3634 &&
    offsetof(StageScriptDistortionView, mode)==0x364c) ? 1 : -1];

__forceinline StageOverlayCameraView &StageCamera(StageScriptView *self)
{
    return reinterpret_cast<StageScriptCameraOwner *>(self)->camera;
}
__forceinline StageScriptDistortionView &StageDistortion(StageScriptView *self)
{
    return *reinterpret_cast<StageScriptDistortionView *>(self);
}
__forceinline CreatedAnimationVmView *ScriptVms(StageScriptView *self)
{
    return reinterpret_cast<StageScriptAnimationOwner *>(self)->scriptVms;
}

static __forceinline StageScriptMachineView &ScriptState(StageScriptView *self)
{
    return *reinterpret_cast<StageScriptMachineView *>(self);
}

static __forceinline StageFogView &CameraFog(StageScriptView *self)
{
    return *reinterpret_cast<StageFogView *>(&StageCamera(self).fogStart);
}

static __forceinline void ScriptVector(CameraVector &output, const float *values)
{
    output.x = values[0];
    output.y = values[1];
    output.z = values[2];
}

static __forceinline void ScriptTweenFrame(StageTimerView &timer, int frame)
{
    unsigned int flags = timer.flags;
    if (!(flags & 1))
    {
        timer.current = 0;
        timer.previous = -999999;
        timer.fraction = 0.0f;
        flags |= 1;
        timer.scale = &g_AnimationTimeScale;
        timer.flags = flags;
    }
    timer.current = 0;
    timer.fraction = 0.0f;
    timer.previous = frame;
}

static __forceinline void ScriptTime(StageTimerView &timer, int frame)
{
    if (!(timer.flags & 1))
    {
        timer.current = 0;
        timer.previous = -999999;
        timer.fraction = 0.0f;
        timer.scale = &g_AnimationTimeScale;
        timer.flags |= 1;
    }
    timer.current = frame;
    timer.previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    timer.fraction = static_cast<float>(frame);
}

static __forceinline float OscillatorSine(float time, double inversePeriod)
{
    const double pi = static_cast<double>(3.1415927410125732f);
    double angle = time * pi;
    float phase = static_cast<float>((angle * 2.0) * inversePeriod - pi);
    return static_cast<float>(sin(static_cast<double>(phase)));
}

}

// Run all due stage instructions, advance tweens, and apply the camera oscillator.
int __stdcall ExecuteStageSceneScript(StageScriptView *self)
{
    StageScriptMachineView &state = ScriptState(self);
    CameraVector bezierA, bezierB;
    for (;;)
    {
        int currentFrame = state.scriptTime.current;
        if (state.instruction->frame > currentFrame)
            break;
        SceneScriptInstruction *instruction = state.instruction;
        const int *words = instruction->Words();
        const float *values = instruction->Values();
        switch (instruction->opcode)
        {
        case 0:
            goto ApplyTweens;
        case 1:
            ScriptTime(state.scriptTime, words[1]);
            state.instruction = reinterpret_cast<SceneScriptInstruction *>(
                state.scriptBase + state.instruction->Words()[0]);
            continue;
        case 2:
        {
            StageCamera(self).updateOffset = StageCamera(self).view.position;
            ScriptVector(StageCamera(self).view.position, values);
            bezierA.x = StageCamera(self).view.position.x - StageCamera(self).updateOffset.x;
            bezierA.y = StageCamera(self).view.position.y - StageCamera(self).updateOffset.y;
            bezierA.z = StageCamera(self).view.position.z - StageCamera(self).updateOffset.z;
            StageCamera(self).updateOffset = bezierA;
            break;
        }
        case 3:
        {
            CameraVector target;
            target.x = values[2];
            target.y = values[3];
            target.z = values[4];
            state.positionTween.duration = words[0];
            state.positionTween.mode = words[1];
            state.positionTween.initial = StageCamera(self).view.position;
            state.positionTween.target = target;
        }
            ScriptTweenFrame(state.positionTween.time, -1);
            break;
        case 4:
            ScriptVector(StageCamera(self).view.direction, values);
            break;
        case 5:
        {
            CameraVector target;
            target.x = values[2];
            target.y = values[3];
            target.z = values[4];
            state.targetTween.duration = words[0];
            state.targetTween.mode = words[1];
            state.targetTween.initial = StageCamera(self).view.direction;
            state.targetTween.target = target;
        }
            ScriptTweenFrame(state.targetTween.time, -1);
            break;
        case 6:
            ScriptVector(StageCamera(self).view.up, values);
            break;
        case 18:
        {
            CameraVector target;
            target.x = values[2];
            target.y = values[3];
            target.z = values[4];
            state.upTween.duration = words[0];
            state.upTween.mode = words[1];
            state.upTween.initial = StageCamera(self).view.up;
            state.upTween.target = target;
            ScriptTweenFrame(state.upTween.time, -1);
            break;
        }
        case 7:
            StageCamera(self).view.fieldOfView = values[0];
            break;
        case 8:
        {
            StageFogView &fog = CameraFog(self);
            fog.packed = words[0];
            const unsigned char *color = reinterpret_cast<const unsigned char *>(&fog.packed);
            const int red = color[0];
            const int green = color[1];
            const int blue = color[2];
            const int alpha = color[3];
            fog.channels[0] = static_cast<float>(red);
            fog.channels[1] = static_cast<float>(green);
            fog.channels[2] = static_cast<float>(blue);
            fog.channels[3] = static_cast<float>(alpha);
            fog.start = values[1];
            fog.end = values[2];
            break;
        }
        case 9:
        {
            StageFogView fog;
            fog.start = values[3];
            fog.end = values[4];
            const unsigned char *color = reinterpret_cast<const unsigned char *>(&words[2]);
            fog.channels[0] = static_cast<float>(color[0]);
            fog.channels[1] = static_cast<float>(color[1]);
            fog.channels[2] = static_cast<float>(color[2]);
            fog.channels[3] = static_cast<float>(color[3]);
            fog.Pack();
            state.fogTween.duration = words[0];
            state.fogTween.mode = words[1];
            state.fogTween.initial = CameraFog(self);
            state.fogTween.target = fog;
            ScriptTweenFrame(state.fogTween.time, -1);
            break;
        }
        case 10:
        {
            ScriptVector(bezierA, values + 2);
            ScriptVector(bezierB, values + 5);
            CameraVector control2;
            control2.x = values[8];
            control2.y = values[9];
            control2.z = values[10];
            state.positionTween.duration = words[0];
            state.positionTween.initial = StageCamera(self).view.position;
            state.positionTween.control1 = bezierA;
            state.positionTween.target = bezierB;
            state.positionTween.control2 = control2;
            state.positionTween.mode = 8;
            ScriptTweenFrame(state.positionTween.time, -1);
            break;
        }
        case 11:
        {
            ScriptVector(bezierA, values + 2);
            ScriptVector(bezierB, values + 5);
            CameraVector control2;
            control2.x = values[8];
            control2.y = values[9];
            control2.z = values[10];
            state.targetTween.duration = words[0];
            state.targetTween.initial = StageCamera(self).view.direction;
            state.targetTween.control1 = bezierA;
            state.targetTween.target = bezierB;
            state.targetTween.control2 = control2;
            state.targetTween.mode = 8;
            ScriptTweenFrame(state.targetTween.time, -1);
            break;
        }
        case 12:
            state.oscillator = static_cast<unsigned char>(words[0]);
            if (!state.oscillator)
            {
                StageCamera(self).view.eyeOffset.x = 0.0f;
                StageCamera(self).view.eyeOffset.y = 0.0f;
                StageCamera(self).view.eyeOffset.z = 0.0f;
            }
            ScriptTweenFrame(state.oscillatorTime, -1);
            break;
        case 13:
            reinterpret_cast<StageScriptRuntimeState &>(g_MainRuntime).state = words[0];
            break;
        case 14:
        {
            int script = words[1];
            if (script >= 0)
            {
                AnimationDocumentView *document = self->document;
                CreatedAnimationVmView *vm = ScriptVms(self) + words[0];
                ResetCreatedAnimationVm(vm);
                StageScriptTextMetrics *metrics = reinterpret_cast<StageScriptTextMetrics *>(vm);
                metrics->width = 16;
                metrics->height = 16;
                InitializeDocumentAnimation(vm, document, script);
            }
            else
            {
                CreatedAnimationVmView *vm = ScriptVms(self) + words[0];
                vm->flags &= ~1u;
            }
            break;
        }
        case 17:
        {
            StageSceneMesh *mesh = StageDistortion(self).mesh;
            if (mesh)
            {
                ReleaseAnimationIdCollection(reinterpret_cast<AnimationIdCollectionView *>(mesh));
                ::operator delete(mesh);
            }
            StageDistortion(self).minimumRadius = 112.0f;
            StageDistortion(self).mesh = 0;
            StageDistortion(self).unknown3640 = 0xffffffff;
            StageDistortion(self).radius = 192.0f;
            float phase = NormalizeAngle(0.0f);
            StageDistortion(self).phaseY = StageDistortion(self).phaseX = phase;
            StageDistortion(self).mode = state.instruction->Words()[0];
            if (StageDistortion(self).minimumRadius > 0.0f)
            {
                if (StageDistortion(self).mode == 1)
                    StageDistortion(self).mesh = new StageSceneMesh(17, 7);
                else
                    StageDistortion(self).mesh = new StageSceneMesh(17, 17);
            }
            break;
        }
        }
        state.instruction = reinterpret_cast<SceneScriptInstruction *>(
            reinterpret_cast<unsigned char *>(state.instruction) + state.instruction->byteSize);
    }
    AdvanceStageTimer(&state.scriptTime);

ApplyTweens:
    if (state.targetTween.duration)
        StageCamera(self).view.direction = StepStageVectorTween(&state.targetTween);
    if (state.positionTween.duration)
        StageCamera(self).view.position = StepStageVectorTween(&state.positionTween);
    if (state.fogTween.duration)
    {
        StageFogView fog;
        fog = StepStageFogTween(&state.fogTween);
        CameraFog(self) = fog;
    }

    if (state.upTween.duration)
        StageCamera(self).view.up = StepStageVectorTween(&state.upTween);

    float value;
    if (!state.oscillator) return 0;
    switch (state.oscillator)
    {
    case 1:
    {
        const double pi = static_cast<double>(3.1415927410125732f);
        double angle = state.oscillatorTime.fraction * pi;
        float phase = NormalizeAngle(static_cast<float>((angle * 2.0) * (1.0 / 512.0)));
        value = static_cast<float>(cos(static_cast<double>(phase)));
        StageCamera(self).view.eyeOffset.x = static_cast<float>(-50.0 * (value - 1.0));
        StageCamera(self).view.up.x = static_cast<float>((value - 1.0) * -static_cast<double>(0.1f));
        AdvanceStageTimer(&state.oscillatorTime);
        if (state.oscillatorTime.current >= 512)
            SetStageTimer(&state.oscillatorTime, 0);
        return 0;
    }
    case 2:
    {
        const double pi = static_cast<double>(3.1415927410125732f);
        double angle = state.oscillatorTime.fraction * pi;
        float phase = NormalizeAngle(static_cast<float>((angle * 2.0) * (1.0 / 2048.0)));
        value = static_cast<float>(sin(static_cast<double>(phase)));
        StageCamera(self).view.eyeOffset.x = static_cast<float>(value * 50.0);
        float twice = NormalizeAngle(static_cast<float>(phase + phase));
        float other = static_cast<float>(sin(static_cast<double>(twice)));
        StageCamera(self).view.eyeOffset.z = static_cast<float>(other * 50.0);
        StageCamera(self).view.up.x = static_cast<float>(-value * static_cast<double>(0.05f));
        AdvanceStageTimer(&state.oscillatorTime);
        if (state.oscillatorTime.current >= 2048)
            SetStageTimer(&state.oscillatorTime, 0);
        return 0;
    }
    case 5:
    {
        const double pi = static_cast<double>(3.1415927410125732f);
        double angle = state.oscillatorTime.fraction * pi;
        float phase = static_cast<float>((angle * 2.0) * (1.0 / 2048.0) - pi);
        value = static_cast<float>(sin(static_cast<double>(phase)));
        StageCamera(self).view.eyeOffset.x = static_cast<float>(value * 70.0);
        float twice = NormalizeAngle(static_cast<float>(phase + phase));
        float other = static_cast<float>(sin(static_cast<double>(twice)));
        StageCamera(self).view.eyeOffset.z = static_cast<float>(other * 200.0);
        StageCamera(self).view.up.x = static_cast<float>(-value * static_cast<double>(0.1f));
        AdvanceStageTimer(&state.oscillatorTime);
        if (state.oscillatorTime.current >= 2048)
            SetStageTimer(&state.oscillatorTime, 0);
        return 0;
    }
    case 6:
        value = OscillatorSine(state.oscillatorTime.fraction, 1.0 / 1024.0);
        StageCamera(self).view.eyeOffset.x = static_cast<float>(-50.0 * value);
        StageCamera(self).view.up.x = static_cast<float>(-value * static_cast<double>(0.1f));
        AdvanceStageTimer(&state.oscillatorTime);
        if (state.oscillatorTime.current >= 1024)
            SetStageTimer(&state.oscillatorTime, 0);
        return 0;
    case 7:
        value = OscillatorSine(state.oscillatorTime.fraction, 1.0 / 512.0);
        StageCamera(self).view.eyeOffset.x = static_cast<float>(-15.0 * value);
        StageCamera(self).view.up.x = static_cast<float>(-value * static_cast<double>(0.01f));
        AdvanceStageTimer(&state.oscillatorTime);
        if (state.oscillatorTime.current >= 512)
            SetStageTimer(&state.oscillatorTime, 0);
        return 0;
    default:
        return 0;
    }
    return 0;
}
