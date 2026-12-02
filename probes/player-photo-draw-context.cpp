#include "PlayerPhotoDraw.hpp"
extern "C" int (__stdcall *g_PhotoScoreDrawEntry)(PhotoCameraView *)=DrawPlayerPhotoScores;
extern "C" int (__stdcall *g_PhotoFrameDrawEntry)(PhotoCameraView *)=DrawPlayerPhotoFrame;
extern "C" int __stdcall PlayerPhotoDrawProbe(PhotoCameraView *camera,int frame)
{
    return frame?DrawPlayerPhotoFrame(camera):DrawPlayerPhotoScores(camera);
}
