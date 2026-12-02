#include "AnimationVertexDraw.hpp"
extern "C" int __stdcall AnimationVertexDrawProbe(CreatedAnimationVmView *vm,AnimationManagerView *manager,void *buffer,unsigned int count,int fan)
{
    if (fan) return DrawAnimationVertexFan(vm,manager,buffer,count);
    return DrawAnimationVertexStrip(vm,manager,buffer,count);
}
