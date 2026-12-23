#include "PlayerPhotoUpdate.hpp"
#include "PlayerPhotoEffects.hpp"
#include "PhotoCaptureRecords.hpp"
#include "PhotoEnemyCapture.hpp"
#include "AnimationVmPlacement.hpp"
#include "AnimationVmVisibility.hpp"
#include "SceneMessage.hpp"
#include "LaserPhotoClear.hpp"
#include "PlayerCameraShotResult.hpp"
#include "AnimationVmActions.hpp"
#include "PhotoGeometry.hpp"
#include "DebugText.hpp"
#include "GameState.hpp"
#include "RuntimeFramePacing.hpp"
#include <math.h>
#include <string.h>
#include <time.h>

// Ordinary source interfaces for dependencies whose native LTCG register
// assignments are private. These declarations do not assert native ABIs.
int __stdcall IntersectPhotoSegments(float ax, float ay, float bx, float by,
    float cx, float cy, float dx, float dy, float *x, float *y);
extern RuntimeFramePacingView g_RuntimePacing;

namespace
{
#pragma pack(push, 4)
struct PhotoUpdateRecord
{
    unsigned int magic;
    unsigned char format, bytesPerPixel;
    unsigned short group, scene, version;
    unsigned short width, height;
    short cropX, cropY, cropWidth, cropHeight;
    unsigned short halfWidth, halfHeight;
    __time64_t capturedAt;
    float quality;
    PlayerCameraShotSummary summary;
    float angle;
    int savedScore;
    unsigned int checksum, hasPixels;
    int score;
    char comment[0x50];
};
#pragma pack(pop)
struct PhotoUpdateHud
{
    unsigned char unknown000[0xc];
    unsigned int indicatorIds[11], secondaryIds[11];
    unsigned char unknown064[4];
    unsigned char baseVms[2][0x4bc];
    CameraVector center;
    int textureWidth, textureHeight, width, height;
    RECT crop;
    int clippedLeft, clippedTop, clippedRight, clippedBottom;
    CameraVector inner[4], outer[4];
    unsigned char unknowna7c[4];
    float angle;
    int slot;
    PhotoUpdateRecord records[11];
    AnimationVmId photoIds[11];
    unsigned char bonusVms[30][0x4bc];
    unsigned int bonusAnimationIds[30];
    DebugTextId bonusTextIds[30];
    int bonusCount;
    CameraVector bonusEnd;
    float multiplier;
    AnimationDocumentView *document;
    int successful;
    unsigned int flags;
    int time;
};
struct PhotoMenuView
{
    unsigned char unknown000[0x14];
    AnimationVmId animationIds[2];
    unsigned char unknown01c[0x78 - 0x1c];
    char comment[0x50];
};
struct PhotoCopyRequest
{
    int life, textureIndex, sourceX, sourceY, width, height;
    int destinationX, destinationY, destinationWidth, destinationHeight;
};
struct PhotoPlayerView
{
    unsigned char unknown000[0x3834];
    int shotIndex, unknown3838, limit;
};
struct PhotoRefreshView
{
    unsigned char unknown000[0x2604];
    AnimationDocumentView *document;
};
struct PhotoVmView
{
    unsigned char unknown000[0x2c];
    float angle;
    unsigned char unknown030[0x44 - 0x30];
    float scaleY;
    unsigned char unknown048[0x60 - 0x48];
    float width, height;
    unsigned char unknown068[0x13c - 0x68];
    unsigned int alphaStart, alphaEnd, alphaUnused[2];
    StageTimerView alphaTime;
    int alphaDuration, alphaMode;
    unsigned char unknown168[0x3c4 - 0x168];
    unsigned int color;
    unsigned char unknown3c8[0x428 - 0x3c8];
    int script;
    unsigned char unknown42c[0x484 - 0x42c];
    unsigned int flags;
};
typedef char PhotoUpdateRecordSize[(sizeof(PhotoUpdateRecord)==0xec)?1:-1];
typedef char PhotoUpdateSummaryOffset[(offsetof(PhotoUpdateRecord,summary)==0x28)?1:-1];
typedef char PhotoUpdateScoreOffset[(offsetof(PhotoUpdateRecord,score)==0x98)?1:-1];
typedef char PhotoUpdateCenterOffset[(offsetof(PhotoUpdateHud,center)==0x9e0)?1:-1];
typedef char PhotoUpdateRecordsOffset[(offsetof(PhotoUpdateHud,records)==0xa88)?1:-1];
typedef char PhotoUpdateBonusOffset[(offsetof(PhotoUpdateHud,bonusVms)==0x14d8)?1:-1];
typedef char PhotoUpdateCountOffset[(offsetof(PhotoUpdateHud,bonusCount)==0xa3d0)?1:-1];
typedef char PhotoUpdateFlagsOffset[(offsetof(PhotoUpdateHud,flags)==0xa3ec)?1:-1];
typedef char PhotoUpdateHudSize[(sizeof(PhotoUpdateHud)==0xa3f4)?1:-1];
typedef char PhotoVmAlphaOffset[(offsetof(PhotoVmView,alphaTime)==0x14c)?1:-1];
typedef char PhotoVmColorOffset[(offsetof(PhotoVmView,color)==0x3c4)?1:-1];
typedef char PhotoVmScriptOffset[(offsetof(PhotoVmView,script)==0x428)?1:-1];

static __forceinline PhotoMenuView *PhotoMenu()
{
    return reinterpret_cast<PhotoMenuView *>(g_SceneTaskOwner4B6780);
}
static __forceinline PhotoPlayerView *PhotoPlayer()
{
    return reinterpret_cast<PhotoPlayerView *>(g_PlayerSystem);
}
static __forceinline void CopyPhotoComment(char *out, const char *in)
{
    do { *out++ = *in; } while (*in++);
}
static __forceinline AnimationVmView *FindPhotoAnimation(unsigned int id)
{
    if (!id)
        return 0;
    AnimationVmLinkView *link;
    for (link = g_AnimationManager->active; link; link = link->next)
        if (link->vm->id == static_cast<int>(id))
            return link->vm;
    for (link = g_AnimationManager->secondary; link; link = link->next)
        if (link->vm->id == static_cast<int>(id))
            return link->vm;
    return 0;
}
static __forceinline void HidePhotoAnimation(unsigned int id)
{
    AnimationVmView *vm = FindPhotoAnimation(id);
    if (vm)
    {
        vm->flags &= ~2u;
        if (!vm->childInterruptMode)
            for (AnimationVmLinkView *link=vm->children; link; link=link->next)
                link->vm->flags &= ~2u;
    }
}
static __forceinline DebugTextEntryView *PhotoText(DebugTextManagerView *manager, unsigned int id)
{
    for (int i=0; i<manager->count; ++i)
        if (manager->entries[i].id==id) return &manager->entries[i];
    return reinterpret_cast<DebugTextEntryView *>(manager->unknown1c68c);
}
static __forceinline void FadePhotoAlpha(unsigned char *alpha, unsigned int factor)
{
    if (*alpha) *alpha=static_cast<unsigned char>(*alpha*factor/255);
}
static __forceinline void FadePhotoRows(PhotoUpdateHud *hud, D3DLOCKED_RECT *locked, bool bottom)
{
    unsigned char factor=0;
    int row=bottom ? hud->crop.bottom-1 : hud->crop.top;
    for (int i=0; i<12; ++i, row+=bottom ? -1 : 1)
    {
        factor+=19;
        for (int x=hud->crop.left; x<hud->crop.right; ++x)
            FadePhotoAlpha(static_cast<unsigned char *>(locked->pBits)+locked->Pitch*row+x*4+3,factor);
    }
}
static __forceinline void AdvancePhotoColumnAlpha(unsigned char *alpha, unsigned char &factor)
{
    const unsigned char sample = *alpha;
    factor += 19;
    if (sample)
        *alpha = static_cast<unsigned char>(sample * static_cast<unsigned int>(factor) / 255);
}

template<int Step>
static __forceinline void FadePhotoColumns(D3DLOCKED_RECT *locked, int row, int x)
{
    unsigned char factor = 0;
    unsigned char *alpha = static_cast<unsigned char *>(locked->pBits) + locked->Pitch * row + (x + Step) * 4 + 3;
    // The ramp advances by six pixels twice, in either direction.
    for (int group = 2; group; --group, alpha += Step * 24)
    {
        AdvancePhotoColumnAlpha(alpha - Step * 4, factor);
        AdvancePhotoColumnAlpha(alpha, factor);
        AdvancePhotoColumnAlpha(alpha + Step * 4, factor);
        AdvancePhotoColumnAlpha(alpha + Step * 8, factor);
        AdvancePhotoColumnAlpha(alpha + Step * 12, factor);
        AdvancePhotoColumnAlpha(alpha + Step * 16, factor);
    }
}
static __forceinline void AppendPhotoCropCorner(const RECT &crop, const CameraVector &corner,
    CameraVector *points, int &count)
{
    if (corner.x <= static_cast<float>(crop.right) && static_cast<float>(crop.left) <= corner.x &&
        corner.y <= static_cast<float>(crop.bottom) && static_cast<float>(crop.top) <= corner.y)
    {
        points[count].x = corner.x;
        points[count++].y = corner.y;
    }
}
static __forceinline void TranslatePhotoCorners(CameraVector &inner, CameraVector &outer, float x, float y)
{
    inner.x -= x;
    inner.y -= y;
    outer.x -= x;
    outer.y -= y;
}
static __forceinline void SetPhotoBonusAlpha(PhotoVmView *vm, int alpha)
{
    if (!vm->script) return;
    vm->alphaDuration=16;
    vm->alphaUnused[0]=vm->alphaUnused[1]=0;
    vm->alphaMode=0;
    vm->alphaStart=static_cast<unsigned char>(vm->color>>24);
    vm->alphaEnd=alpha;
    if (!(vm->alphaTime.flags&1))
    {
        vm->alphaTime.fraction=0;
        vm->alphaTime.current=0;
        vm->alphaTime.previous=-999999;
        vm->alphaTime.scale=&g_AnimationTimeScale;
        vm->alphaTime.flags|=1;
    }
    vm->alphaTime.fraction=0;
    vm->alphaTime.current=0;
    vm->alphaTime.previous=-1;
}
}

int __stdcall UpdatePlayerPhoto(PhotoCameraView *camera)
{
    PhotoUpdateHud *hud=reinterpret_cast<PhotoUpdateHud *>(camera);
    const unsigned int captureFlags=hud->flags;
    if (captureFlags&1)
    {
        const int phase=hud->time;
        if (phase==1)
        {
            CameraVector screen;
            screen.x = static_cast<float>(hud->center.x+128.0+192.0);
            screen.y = static_cast<float>(hud->center.y+16.0);
            screen.z = 0;
            if (!hud->successful)
            {
                hud->flags=captureFlags|2;
                hud->crop.top=hud->crop.left=0;
                hud->crop.right=hud->textureWidth;
                hud->crop.bottom=hud->textureHeight;
            }
            else
            {
                int originalWidth=hud->textureWidth;
                int halfWidth=originalWidth/2;
                int left=static_cast<int>(screen.x)-halfWidth;
                hud->clippedLeft=hud->clippedTop=hud->clippedRight=hud->clippedBottom=0;
                int right=left+originalWidth;
                int sourceLeft=left;
                if (static_cast<float>(left)<128.0f) { sourceLeft=128; hud->clippedLeft=1; }
                if (static_cast<float>(right)>=512.0f) { right=511; hud->clippedRight=1; }
                int originalHeight=hud->textureHeight;
                int halfHeight=originalHeight/2;
                int top=static_cast<int>(screen.y)-halfHeight;
                int bottom=top+originalHeight;
                int sourceTop=top;
                if (static_cast<float>(top)<16.0f) { sourceTop=16; hud->clippedTop=1; }
                if (static_cast<double>(bottom)>=464.0) { bottom=463; hud->clippedBottom=1; }
                CameraVector rectangle[4];
                hud->crop.left=sourceLeft-left;
                const float cropLeft=static_cast<float>(hud->crop.left);
                rectangle[0].x=rectangle[3].x=cropLeft;
                hud->crop.top=sourceTop-top;
                const float cropTop=static_cast<float>(hud->crop.top);
                rectangle[0].y=rectangle[1].y=cropTop;
                hud->crop.right=right-left;
                const float cropRight=static_cast<float>(hud->crop.right);
                rectangle[1].x=rectangle[2].x=cropRight;
                hud->crop.bottom=bottom-top;
                const float cropBottom=static_cast<float>(hud->crop.bottom);
                rectangle[2].y=rectangle[3].y=cropBottom;
                CameraVector points[24];
                int count=0;
                for (int i=0; i<4; ++i)
                    for (int j=0; j<4; ++j)
                    {
                        const CameraVector *a=&hud->outer[j], *b=&hud->outer[(j+1)%4];
                        const CameraVector *c=&rectangle[i], *d=&rectangle[(i+1)%4];
                        if (IntersectPhotoSegments(a->x,a->y,b->x,b->y,c->x,c->y,d->x,d->y,
                            &points[count].x,&points[count].y)) ++count;
                    }
                for (int i=0; i<4; ++i)
                    if (PhotoPointInRectangle(hud->outer[0].x,hud->outer[0].y,
                        hud->outer[1].x,hud->outer[1].y,hud->outer[2].x,hud->outer[2].y,
                        rectangle[i].x,rectangle[i].y))
                    {
                        points[count].x=rectangle[i].x;
                        points[count++].y=rectangle[i].y;
                    }
                AppendPhotoCropCorner(hud->crop, hud->outer[0], points, count);
                AppendPhotoCropCorner(hud->crop, hud->outer[1], points, count);
                AppendPhotoCropCorner(hud->crop, hud->outer[2], points, count);
                AppendPhotoCropCorner(hud->crop, hud->outer[3], points, count);
                int minX=999,minY=999,maxX=-999,maxY=-999;
                for (int i=0; i<count; ++i)
                {
                    if (points[i].x<static_cast<float>(minX)) minX=static_cast<int>(points[i].x-1.0);
                    if (points[i].x>static_cast<float>(maxX)) maxX=static_cast<int>(points[i].x+1.0);
                    if (points[i].y<static_cast<float>(minY)) minY=static_cast<int>(points[i].y-1.0);
                    if (points[i].y>static_cast<float>(maxY)) maxY=static_cast<int>(points[i].y+1.0);
                }
                if (count>0)
                {
                    if (minX<0) minX=0;
                    if (minY<0) minY=0;
                }
                if (maxX>=originalWidth) maxX=originalWidth-1;
                if (maxY>=originalHeight) maxY=originalHeight-1;
                hud->textureWidth=maxX-minX;
                hud->textureHeight=maxY-minY;
                left+=minX;
                top+=minY;
                hud->crop.top=hud->crop.left=0;
                hud->crop.right=maxX-minX;
                hud->crop.bottom=maxY-minY;
                float cropX = static_cast<float>(minX);
                float cropY = static_cast<float>(minY);
                TranslatePhotoCorners(hud->inner[0], hud->outer[0], cropX, cropY);
                TranslatePhotoCorners(hud->inner[1], hud->outer[1], cropX, cropY);
                TranslatePhotoCorners(hud->inner[2], hud->outer[2], cropX, cropY);
                TranslatePhotoCorners(hud->inner[3], hud->outer[3], cropX, cropY);
                sourceLeft=left;
                sourceTop=top;
                if (static_cast<float>(sourceLeft)<128.0f) sourceLeft=128;
                if (static_cast<float>(sourceTop)<16.0f) sourceTop=16;
                if (static_cast<float>(sourceLeft+hud->crop.right)>=512.0f)
                    sourceLeft=static_cast<int>(512.0-hud->crop.right);
                if (static_cast<double>(sourceTop+hud->crop.bottom)>464.0)
                    sourceTop=static_cast<int>(464.0-hud->crop.bottom);
                const int width=hud->crop.right-hud->crop.left;
                const int height=hud->crop.bottom-hud->crop.top;
                const int destinationX=hud->crop.left, destinationY=hud->crop.top;
                const int x=sourceLeft+destinationX, y=sourceTop+destinationY;
                const int slot=hud->slot;
                PhotoCopyRequest *requests=reinterpret_cast<PhotoCopyRequest *>(g_AnimationManager);
                for (unsigned int i=0; i<4; ++i)
                    if (requests[i].life<0)
                    {
                        PhotoCopyRequest *request=&reinterpret_cast<PhotoCopyRequest *>(g_AnimationManager)[i];
                        request->textureIndex=slot;
                        request->sourceX=x;
                        request->sourceY=y;
                        request->life=30;
                        request->width=width;
                        request->height=height;
                        request->destinationX=destinationX;
                        request->destinationY=destinationY;
                        request->destinationWidth=width;
                        request->destinationHeight=height;
                        break;
                    }
                g_RuntimePacing.drawCounter=99;
                g_SceneController->flags|=0x80;
                hud->flags&=~2u;
            }
            g_SceneController->flags=(g_SceneController->flags&~1u)|2;
            PhotoMenuView *menu=PhotoMenu();
            HidePhotoAnimation(menu->animationIds[0].value);
            HidePhotoAnimation(menu->animationIds[1].value);
        }
        else if (phase==2)
        {
            CameraVector screen;
            screen.x = static_cast<float>(hud->center.x+128.0+192.0);
            screen.y = static_cast<float>(hud->center.y+16.0);
            screen.z = hud->center.z;
            AnimationVmId *old=&hud->photoIds[hud->slot];
            if (!FindAnimationVm(g_AnimationManager, *old)) old->value=0;
            else RetireAnimationVmById(*old);
            hud->photoIds[hud->slot]=CreatePhotoAnimation(hud->document,hud->slot*2);
            AnimationVmView *vm=FindAnimationVm(g_AnimationManager,hud->photoIds[hud->slot]);
            vm->sprite->u1=static_cast<float>(hud->textureWidth*0.001953125);
            vm->sprite->v1=static_cast<float>(hud->textureHeight*0.001953125);
            PhotoVmView *photoVm=reinterpret_cast<PhotoVmView *>(vm);
            photoVm->flags|=8;
            photoVm->width=static_cast<float>(hud->textureWidth);
            photoVm->flags|=8;
            photoVm->height=static_cast<float>(hud->textureHeight);
            RefreshPhotoAnimationGeometry(vm);
            SetAnimationVmPositionById(hud->photoIds[hud->slot],screen);
            PhotoMenuView *menu=PhotoMenu();
            ShowAnimationVm(menu->animationIds[0]);
            ShowAnimationVm(menu->animationIds[1]);
            if (!(hud->flags&2))
            {
                CameraVector size;
                size.x = static_cast<float>(hud->width);
                size.y = static_cast<float>(hud->height);
                size.z = 0;
                ClearLasersInPhoto(&hud->center,&size,hud->angle);
                ClearEnemiesInPhoto(&hud->center,&size,hud->angle);
                FinishEnemyPhotoCapture(g_PlayerCameraEnemies);
                StartSceneMessage(4,15,1,static_cast<int>(0xc0ffafcfu),0x49);
                if (hud->records[hud->slot].summary.flags&1) AddPhotoScore(hud->records[hud->slot].score);
                if (!g_SceneController->mode74)
                {
                    SceneScoreRecordView *scene=CurrentPhotoSceneScore();
                    if (scene->attemptCount<999999) ++scene->attemptCount;
                    _time64(&hud->records[hud->slot].capturedAt);
                    BestShotRecordView *best=CurrentBestShot();
                    float *quality=reinterpret_cast<float *>(best->header.unknown024);
                    *quality=CurrentPhotoQuality();
                    hud->records[hud->slot].quality=*quality;
                    hud->records[hud->slot].magic=0x32545342;
                    hud->records[hud->slot].width=static_cast<unsigned short>(hud->textureWidth);
                    hud->records[hud->slot].height=static_cast<unsigned short>(hud->textureHeight);
                    hud->records[hud->slot].cropX=static_cast<short>(hud->crop.left);
                    hud->records[hud->slot].cropY=static_cast<short>(hud->crop.top);
                    hud->records[hud->slot].cropWidth=static_cast<short>(hud->crop.right)-static_cast<short>(hud->crop.left);
                    hud->records[hud->slot].cropHeight=static_cast<short>(hud->crop.bottom)-static_cast<short>(hud->crop.top);
                    hud->records[hud->slot].angle=hud->angle;
                    hud->records[hud->slot].halfWidth=static_cast<unsigned short>(hud->textureWidth)>>1;
                    hud->records[hud->slot].halfHeight=static_cast<unsigned short>(hud->textureHeight)>>1;
                    hud->records[hud->slot].savedScore=hud->records[hud->slot].score;
                    SelectedSceneView *selected=g_SelectedScene;
                    hud->records[hud->slot].group=static_cast<short>(selected->group)+1;
                    hud->records[hud->slot].scene=static_cast<short>(selected->scene)+1;
                    hud->records[hud->slot].format=5;
                    hud->records[hud->slot].version=0x100;
                    hud->records[hud->slot].bytesPerPixel=
                        (hud->document->textures[hud->slot].bytesPerPixel==4)*2+2;
                    if (hud->slot!=10)
                    {
                        if (PhotoMenu()) CopyPhotoComment(hud->records[hud->slot].comment,PhotoMenu()->comment);
                        else memset(hud->records[hud->slot].comment,0,0x50);
                        scene=CurrentPhotoSceneScore();
                        if (!(scene->flags&2) && scene->photoMetricC<hud->records[hud->slot].score)
                        {
                            g_ScoreData->ReleaseBestShot(g_GameState.playerCharacter,g_GameState.currentSceneIndex);
                            int slot=hud->slot;
                            CurrentPhotoSceneScore()->photoMetricC=hud->records[slot].score;
                            CurrentBestShot()->pendingSave=1;
                            slot=hud->slot;
                            unsigned int *out=reinterpret_cast<unsigned int *>(CurrentBestShot());
                            const unsigned int *in=reinterpret_cast<const unsigned int *>(&hud->records[slot]);
                            for (int i=0; i<0x25; ++i) *out++=*in++;
                            slot=hud->slot;
                            scene=CurrentPhotoSceneScore();
                            scene->capturedAt=hud->records[slot].capturedAt;
                            if (PhotoMenu())
                            {
                                const char *comment=PhotoMenu()->comment;
                                CopyPhotoComment(CurrentBestShot()->comment,comment);
                            }
                            else memset(CurrentBestShot()->comment,0,0x50);
                            slot=hud->slot;
                            best=CurrentBestShot();
                            // The slot is reloaded after the dependency calls.
                            if (slot==10)
                            {
                                best->photoIndex=-1;
                                CaptureBestShotPixels(hud->slot,camera);
                            }
                            else best->photoIndex=slot;
                        }
                    }
                }
            }
            IDirect3DSurface9 *surface=0;
            hud->document->textures[hud->slot].texture->GetSurfaceLevel(0,&surface);
            D3DLOCKED_RECT locked;
            surface->LockRect(&locked,0,0);
            D3DSURFACE_DESC description;
            surface->GetDesc(&description);
            float deltaX=hud->inner[1].x-hud->inner[0].x;
            float absoluteX=static_cast<float>(fabs(deltaX));
            if (!(absoluteX<0.5f || static_cast<float>(fabs(static_cast<float>(
                hud->inner[1].y-hud->inner[0].y)))<0.5f))
            {
                FillPhotoTriangle(camera,&hud->inner[0],&hud->inner[1],&hud->inner[2],0xfe,&locked);
                FillPhotoTriangle(camera,&hud->inner[0],&hud->inner[3],&hud->inner[2],0xfe,&locked);
                if (hud->clippedTop && hud->document->textures[hud->slot].bytesPerPixel==4)
                    FadePhotoRows(hud,&locked,false);
                if (hud->clippedBottom && hud->document->textures[hud->slot].bytesPerPixel==4)
                    FadePhotoRows(hud,&locked,true);
                for (int y=hud->crop.top; y<hud->crop.bottom; ++y)
                {
                    if (hud->clippedLeft && hud->document->textures[hud->slot].bytesPerPixel==4)
                        FadePhotoColumns<1>(&locked,y,hud->crop.left);
                    if (hud->clippedRight && hud->document->textures[hud->slot].bytesPerPixel==4)
                        FadePhotoColumns<-1>(&locked,y,hud->crop.right-1);
                }
                FillPhotoTriangle(camera,&hud->outer[0],&hud->outer[1],&hud->outer[2],0,&locked);
                FillPhotoTriangle(camera,&hud->outer[0],&hud->outer[3],&hud->outer[2],0,&locked);
            }
            else
            {
                if (!hud->clippedTop || hud->document->textures[hud->slot].bytesPerPixel!=4)
                    for (int y=0; y<hud->crop.top+3; ++y)
                        memset(static_cast<unsigned char *>(locked.pBits)+locked.Pitch*y,0xfe,
                            hud->document->textures[hud->slot].bytesPerPixel*hud->textureWidth);
                else FadePhotoRows(hud,&locked,false);
                if (!hud->clippedBottom || hud->document->textures[hud->slot].bytesPerPixel!=4)
                    for (int y=description.Height-1; y>=hud->crop.bottom-3; --y)
                        memset(static_cast<unsigned char *>(locked.pBits)+locked.Pitch*y,0xfe,
                            hud->document->textures[hud->slot].bytesPerPixel*hud->textureWidth);
                else FadePhotoRows(hud,&locked,true);
                for (int y=hud->crop.top; y<hud->crop.bottom; ++y)
                {
                    unsigned char *row=static_cast<unsigned char *>(locked.pBits)+locked.Pitch*y;
                    if (!hud->clippedLeft || hud->document->textures[hud->slot].bytesPerPixel!=4)
                    {
                        unsigned int bytes=hud->document->textures[hud->slot].bytesPerPixel;
                        memset(row+hud->crop.left*bytes,0xfe,bytes*3);
                    }
                    else FadePhotoColumns<1>(&locked,y,hud->crop.left);
                    if (!hud->clippedRight || hud->document->textures[hud->slot].bytesPerPixel!=4)
                    {
                        unsigned int bytes=hud->document->textures[hud->slot].bytesPerPixel;
                        memset(row+(hud->crop.right-3)*bytes,0xfe,bytes*3);
                    }
                    else FadePhotoColumns<-1>(&locked,y,hud->crop.right-1);
                }
            }
            surface->UnlockRect();
            surface->Release();
        }
        else if (phase==10)
        {
            if (!(captureFlags&2) && hud->slot!=10)
            {
                SetAnimationInterrupt(hud->indicatorIds[PhotoPlayer()->shotIndex],1);
                int next=PhotoPlayer()->shotIndex+1;
                if (next<=PhotoPlayer()->limit)
                {
                    CameraVector position;
                    position.x = 0;
                    position.y = 0;
                    position.z = 0;
                    PlayerSystemView *player=g_PlayerSystem;
                    if (player->position.y<284.0f && player->position.y>228.0 &&
                        player->position.x<96.0f && player->position.x>-96.0f)
                        position.y=96.0f;
                    if (next==PhotoPlayer()->limit)
                        CreateDocumentAnimation(hud->document,0x2e,0x17,0,&position);
                    else
                    {
                        CreateDocumentAnimation(hud->document,0x2d,0x17,0,&position);
                        int script=PhotoPlayer()->limit-PhotoPlayer()->shotIndex+0x2d;
                        CreateDocumentAnimation(hud->document,script,0x17,0,&position);
                    }
                }
            }
        }
        else if (phase==35)
        {
            if (!(captureFlags&2) && hud->slot!=10)
            {
                int previous=PhotoPlayer()->shotIndex-1;
                SetAnimationInterrupt(hud->indicatorIds[PhotoPlayer()->shotIndex],1);
                AnimationVmId id=hud->photoIds[hud->slot];
                AnimationVmView *vm=FindAnimationVm(g_AnimationManager,id);
                PhotoVmView *photoVm=reinterpret_cast<PhotoVmView *>(vm);
                float height=photoVm->height*photoVm->scaleY;
                CameraVector position;
                position.x = 0;
                position.y = static_cast<float>(-height*static_cast<double>(0.6f)*0.5);
                position.z = 0;
                RotatePhotoVector(&position,&position,photoVm->angle);
                CameraVector origin;
                const CameraVector *base=PhotoAnimationPosition(&origin,vm);
                position.x=base->x+position.x;
                position.y=base->y+position.y;
                position.z=base->z+position.z;
                PhotoRefreshView *refresh=reinterpret_cast<PhotoRefreshView *>(g_SceneRefresh);
                id=CreatePhotoMarker(refresh->document,&position,11);
                position.y=static_cast<float>(position.y-6.0);
                hud->indicatorIds[previous+1]=id.value;
                refresh=reinterpret_cast<PhotoRefreshView *>(g_SceneRefresh);
                hud->secondaryIds[previous+1]=CreatePhotoMarker(refresh->document,&position,12).value;
            }
            g_SceneController->flags&=~2u;
            hud->flags&=~1u;
        }
        ++hud->time;
        if (hud->time==2) hud->flags|=4;
        else hud->flags&=~4u;
    }
    DebugTextManagerView *text=g_DebugTextManager;
    if (hud->bonusCount)
    {
        for (int i=0; i<hud->bonusCount; ++i)
        {
            PhotoVmView *vm=reinterpret_cast<PhotoVmView *>(hud->bonusVms[i]);
            unsigned char alpha=static_cast<unsigned char>(vm->color>>24);
            reinterpret_cast<unsigned char *>(&PhotoText(text,hud->bonusTextIds[i].value)->color)[3]=alpha;
            PhotoText(text,hud->bonusTextIds[i].value)->unknown120=vm->scaleY;
        }
        // The right-hand region includes its centerline and signed zero.
        // Unordered comparisons fail the activation predicate.
        double threshold=hud->bonusEnd.y+32.0;
        PlayerSystemView *player=g_PlayerSystem;
        if (!(hud->flags&8))
        {
            if (player->position.y<threshold &&
                ((hud->bonusEnd.x<320.0f && player->position.x<0.0f) ||
                 (hud->bonusEnd.x>=320.0f && player->position.x>=0.0f)))
            {
                hud->flags|=8;
                for (int i=0; i<hud->bonusCount; ++i)
                    SetPhotoBonusAlpha(reinterpret_cast<PhotoVmView *>(hud->bonusVms[i]),32);
            }
        }
        else if (!(player->position.y<threshold) ||
            !((hud->bonusEnd.x<320.0f && player->position.x<0.0f) ||
              (hud->bonusEnd.x>=320.0f && player->position.x>=0.0f)))
        {
            hud->flags&=~8u;
            for (int i=0; i<hud->bonusCount; ++i)
                SetPhotoBonusAlpha(reinterpret_cast<PhotoVmView *>(hud->bonusVms[i]),255);
        }
        for (int i=0; i<hud->bonusCount; ++i)
            reinterpret_cast<AnimationVmView *>(hud->bonusVms[i])->Advance();
        if (!(reinterpret_cast<PhotoVmView *>(hud->bonusVms[hud->bonusCount-1])->flags&1)) hud->bonusCount=0;
    }
    reinterpret_cast<AnimationVmView *>(hud->baseVms[0])->Advance();
    reinterpret_cast<AnimationVmView *>(hud->baseVms[1])->Advance();
    return 1;
}
