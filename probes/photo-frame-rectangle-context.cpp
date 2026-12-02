#include "PhotoFrameRectangle.hpp"
extern "C" int __stdcall PhotoFrameRectangleProbe(float x,float y,float width,float height,float angle)
{
    return DrawPhotoFrameRectangle(x,y,width,height,angle);
}
