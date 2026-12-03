#include "CurvedLaserMotion.hpp"

void __stdcall EvaluateCurvedLaserFirstPoint(CurvedLaserActionRecord *action,
    CurvedLaserPointMotionView *point, float *speed, float *angle, float frame);
void __stdcall EvaluateCurvedLaserNextPoint(CurvedLaserActionRecord *action,
    CurvedLaserPointMotionView *point, const CurvedLaserPointMotionView *previous,
    float *speed, float *angle, float previousSpeed, float previousAngle, float frame);

void __stdcall EvaluateCurvedLaserPoint(CurvedLaserActionRecord *actions,
    float *angle, float *speed, CurvedLaserPointMotionView *point,
    const CurvedLaserPointMotionView *previous, float previousSpeed, float previousAngle,
    float frame, int index)
{
    for (; actions; actions = actions->next)
    {
        if (actions->startFrame <= frame && actions->endFrame > frame)
        {
            if (index == 0)
                EvaluateCurvedLaserFirstPoint(actions, point, speed, angle, frame);
            else
                EvaluateCurvedLaserNextPoint(actions, point, previous, speed, angle,
                    previousSpeed, previousAngle, frame);
            return;
        }
    }
}
