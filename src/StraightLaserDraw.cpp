#include "StraightLaserDraw.hpp"
#include "AnimationVmDraw.hpp"
#include "AngleMath.hpp"

namespace
{
struct StraightLaserDrawState
{
    unsigned char unknown000[0x50];
    CameraVector origin;
    unsigned char unknown05c[0xc];
    float angle;
    unsigned char unknown06c[0xc];
    float growth;
};
struct StraightLaserDrawVm
{
    unsigned char unknown000[0x2c];
    float rotation;
};
typedef char StraightLaserDrawGrowthOffset[(offsetof(StraightLaserDrawState, growth) == 0x78) ? 1 : -1];

template<class Laser>
__forceinline int DrawStraightLaser(Laser *laser)
{
    StraightLaserDrawState &state = *reinterpret_cast<StraightLaserDrawState *>(laser);
    laser->body.origin.x = static_cast<float>(state.origin.x + 128.0 + 192.0);
    laser->body.origin.y = static_cast<float>(state.origin.y + 16.0);
    laser->body.origin.z = state.origin.z;
    CreatedAnimationVmView *body = &laser->body;
    reinterpret_cast<StraightLaserDrawVm *>(body)->rotation = AddAngles(state.angle, 1.5707964f);
    body->flags |= 4;
    RenderAnimationVm(body, g_AnimationManager);
    if (state.growth == 0.0f)
    {
        laser->head.origin.x = static_cast<float>(state.origin.x + 128.0 + 192.0);
        laser->head.origin.y = static_cast<float>(state.origin.y + 16.0);
        laser->head.origin.z = state.origin.z;
        RenderAnimationVm(&laser->head, g_AnimationManager);
    }
    return 0;
}
}

int LineLaserDrawView::Draw()
{
    return DrawStraightLaser(this);
}

int InfiniteLaserDrawView::Draw()
{
    return DrawStraightLaser(this);
}
