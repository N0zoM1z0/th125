#include "PlayerCameraUpdate.hpp"
#include "BulletSoundQueue.hpp"
#include "BulletUpdate.hpp"
#include "AnimationVmRetire.hpp"
#include "AngleMath.hpp"
#include "StageTween.hpp"
#include "GameState.hpp"
#include "AnimationVmActions.hpp"
#include "AnimationVmPlacement.hpp"
#include "AnimationVmLookup.hpp"

static __forceinline CameraVector Difference(const CameraVector &a,const CameraVector &b)
{
    CameraVector v;
    v.x = a.x-b.x;
    v.y = a.y-b.y;
    v.z = a.z-b.z;return v;
}
static __forceinline CameraVector Sum(const CameraVector &a,const CameraVector &b)
{
    CameraVector v;
    v.x = a.x+b.x;
    v.y = a.y+b.y;
    v.z = a.z+b.z;return v;
}
static __forceinline CameraVector Scale(const CameraVector &a,float scalar)
{
    CameraVector v;
    v.x = a.x*scalar;
    v.y = a.y*scalar;
    v.z = a.z*scalar;return v;
}
// TH095: viewfinder = (offset - viewfinder) * 0.4f + viewfinder.
static __forceinline void FollowCameraPosition(PlayerCameraUpdateView *camera)
{
    camera->center=Sum(Scale(Difference(camera->position,camera->center),0.4f),camera->center);
}
static __forceinline void InterruptCameraVms(PlayerCameraUpdateView *camera,short interrupt)
{
    SignalBulletAnimation(reinterpret_cast<CreatedAnimationVmView *>(camera->animations[0]),interrupt);
    SignalBulletAnimation(reinterpret_cast<CreatedAnimationVmView *>(camera->animations[1]),interrupt);
    SignalBulletAnimation(reinterpret_cast<CreatedAnimationVmView *>(camera->animations[2]),interrupt);
    SignalBulletAnimation(reinterpret_cast<CreatedAnimationVmView *>(camera->animations[3]),interrupt);
}
static __forceinline CreatedAnimationVmView *ResolveCameraVm(AnimationVmId *id)
{
    return reinterpret_cast<CreatedAnimationVmView *>(ResolveAnimationVmId(*id));
}
static __forceinline void TintCameraVm(AnimationVmId *id,unsigned char color)
{
    CreatedAnimationVmView *vm=ResolveCameraVm(id);
    reinterpret_cast<unsigned char *>(vm)[0x3c6]=255;
    reinterpret_cast<unsigned char *>(vm)[0x3c5]=color;
    reinterpret_cast<unsigned char *>(vm)[0x3c4]=color;
}

void __stdcall UpdatePlayerCamera(PlayerCameraUpdateView *camera)
{
    camera->previousAngle=camera->angle;
    if(g_PlayerCameraInput.pressed&2)
    {
        int sound;
        if(camera->angleOffset<static_cast<double>(-1.7671459f) || camera->angleOffset>2.9452431f)
        { camera->angleOffset=NormalizeAngle(-1.5707964f);sound=0x41; }
        else if(camera->angleOffset<static_cast<double>(-0.19634955f))
        { camera->angleOffset=NormalizeAngle(0.0f);sound=0x40; }
        else if(camera->angleOffset<1.3744469f)
        { camera->angleOffset=NormalizeAngle(1.5707964f);sound=0x41; }
        else { camera->angleOffset=NormalizeAngle(-3.1415927f);sound=0x40; }
        g_BulletSoundPlayer.Play(sound);
    }
    else if(camera->flags&0x100)
    {
        StopPlayerCameraSound(0x42);camera->flags&=~0x100u;
    }
    camera->angle=NormalizeAngle(camera->angleOffset+camera->heading);
    switch(camera->state)
    {
    case 0:
        if(camera->flags&2)
        {
            camera->position=g_PlayerSystem->position;
            FollowCameraPosition(camera);
            PlayerCameraEnemyView *target=g_PlayerCameraEnemies->target;
            if(target)
                camera->heading=PlayerCameraAngleToPlayer(&target->position);
        }
        else
        {
            if(!g_PlayerCameraEnemies->target)
            {
                camera->position=g_PlayerSystem->position;
                camera->position.y=static_cast<float>(camera->position.y-64.0);
                camera->offset.x=0.0f;camera->offset.y=-64.0f;camera->offset.z=0.0f;
            }
            else
            {
                PlayerSystemView *player=g_PlayerSystem;
                int focus=*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(player)+0x247c);
                if(focus==2)camera->radius=56.0f;
                else if(focus==1)
                {
                    float distance=PlayerCameraDistance(&player->position,&camera->center);
                    float targetDistance=PlayerCameraDistance(&g_PlayerCameraEnemies->target->position,&player->position);
                    if(distance<targetDistance)camera->radius=static_cast<float>(distance+2.0);
                    else if(distance>targetDistance)camera->radius=static_cast<float>(distance-2.0);
                    if(camera->radius<56.0)camera->radius=56.0f;
                    if(camera->radius>=88.0f)camera->radius=88.0f;
                }
                else if(camera->radius>=48.0f)camera->radius=static_cast<float>(camera->radius-1.0);
                else if(camera->radius>=44.0f)camera->radius=static_cast<float>(camera->radius+1.0);
                if(*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(player)+0x247c)==0 && g_GameState.playerCharacter!=1)
                {
                    CameraVector movement;
                    movement.x=player->position.x-camera->previousPlayerPosition.x;
                    movement.y=player->position.y-camera->previousPlayerPosition.y;
                    movement.z=player->position.z-camera->previousPlayerPosition.z;
                    float length2=movement.y*movement.y+movement.x*movement.x;
                    float heading;
                    if(length2<static_cast<double>(0.1f))heading=PlayerCameraAngleToPlayer(&g_PlayerCameraEnemies->target->position);
                    else heading=PlayerCameraVectorAngle(&movement);
                    float delta=NormalizeAngle(heading-camera->heading);
                    float absolute=PlayerCameraAbsolute(delta);
                    // TH095 eased the angle by a fixed 0.04; TH125 picks the
                    // easing rate from the size of the turn.
                    if(absolute>=static_cast<double>(0.98174775f))camera->heading+=delta*static_cast<double>(0.06f);
                    else if(absolute>=static_cast<double>(0.7853982f))camera->heading+=delta*static_cast<double>(0.08f);
                    else if(absolute>=0.5890486f)camera->heading+=delta*static_cast<double>(0.12f);
                    else if(absolute>=static_cast<double>(0.3926991f))camera->heading+=delta*static_cast<double>(0.15f);
                    else camera->heading+=delta*static_cast<double>(0.23f);
                    camera->offset.SetPolar(camera->heading,camera->radius);
                }
                else
                {
                    camera->offset=Difference(g_PlayerCameraEnemies->target->position,player->position);
                    PlayerCameraVectorLength(&camera->offset,&camera->offset,camera->radius);
                    camera->heading=PlayerCameraAngleToPlayer(&g_PlayerCameraEnemies->target->position);
                }
                camera->position=Sum(camera->offset,g_PlayerSystem->position);
                camera->previousPlayerPosition=g_PlayerSystem->position;
            }
            // As TH095, every arm follows; only focus also re-aims the heading.
            if(*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_PlayerSystem)+0x247c)!=0)
            {
                FollowCameraPosition(camera);
                CameraVector relative;
                relative.x=camera->center.x-g_PlayerSystem->position.x;
                relative.y=camera->center.y-g_PlayerSystem->position.y;
                relative.z=camera->center.z-g_PlayerSystem->position.z;
                camera->heading=PlayerCameraVectorAngle(&relative);
            }
            else if(*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_PlayerSystem)+0x4d4)!=0)
                FollowCameraPosition(camera);
            else
                FollowCameraPosition(camera);
        }
        if(camera->center.x<-176.0f)camera->center.x=-176.0f;
        else if(camera->center.x>176.0f)camera->center.x=176.0f;
        if(camera->center.y<16.0f)camera->center.y=16.0f;
        else if(camera->center.y>432.0)camera->center.y=432.0f;
        goto charge;
    case 1:
        MovePlayerCamera(camera);
        if(!(g_PlayerCameraInput.current&1)){ReleasePlayerCamera(camera);break;}
        if(camera->stateTime.current>=4)camera->charge=static_cast<float>(camera->charge-static_cast<double>(0.023809524f));
        if(camera->charge<=0.0f){ExhaustPlayerCamera(camera);break;}
        if(g_SceneController->flags&0x200)StopPlayerCameraSound(0x3d);
        goto aiming;
    case 2:
        if(camera->stateTime.current!=camera->stateTime.previous && camera->stateTime.current==20)
        {
            PlayerSystemView *player=g_PlayerSystem;
            int state=*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(player)+0x4d4);
            if(state==0 || state==1 || state==2)
            {
                ResetPlayerCameraAnimation(&player->vm,player->document,0);
                player=g_PlayerSystem;
            }
            CameraVector position;
            if(camera->flags&1)
            {
                if(!(g_SceneController->flags&0x200))PlayPositionedBulletSound(0x0f,camera->center.x);
                AnimationVmId id=SpawnDocumentAnimation(g_PlayerCameraHud->document,0x22,0,0,0);
                SetAnimationVmPositionById(id,*PlayerCameraScreenPosition(&position,&player->position));
            }
            else
            {
                if(!(g_SceneController->flags&0x200))PlayPositionedBulletSound(0x11,camera->center.x);
                AnimationVmId id=SpawnDocumentAnimation(g_PlayerCameraHud->document,0x23,0,0,0);
                SetAnimationVmPositionById(id,*PlayerCameraScreenPosition(&position,&player->position));
            }
        }
        if(camera->stateTime.current>=60){camera->state=3;SetStageTimer(&camera->stateTime,0);}
        break;
    case 3:
        if(camera->stateTime.current>=20)camera->state=0;
charge:
        ChargePlayerCamera(camera);
        if(camera->readyTime.current>=60)
        {
            if(camera->charge>=1.0f)
            {
                if((camera->flags&0x18)!=8)
                {
                    camera->flags=(camera->flags&~0x10u)|8;
                    if(!(g_SceneController->flags&0x200))g_BulletSoundPlayer.Play(0x20);
                    if(HasPlayerCameraAnimation(&camera->animationIds[10])){RetireAnimationVmById(camera->animationIds[10]);camera->animationIds[10]=0;}
                    if(!camera->animationIds[9])camera->animationIds[9]=SpawnDocumentAnimation(g_PlayerCameraHud->document,0x20,0,0,0);
                    if(camera->flags&0x80)SetAnimationInterruptById(camera->animationIds[0],7);
                    else SetAnimationInterruptById(camera->animationIds[0],2);
                    SetAnimationInterruptById(camera->animationIds[1],2);
                    InterruptCameraVms(camera,2);
                }
                camera->extent.x=192.0f;camera->extent.y=256.0f;camera->extent.z=0.0f;
                if(PlayerCameraHasTarget(camera,0,0,0,0))TintCameraVm(&camera->animationIds[0],0x20);
                else TintCameraVm(&camera->animationIds[0],0xff);
            }
            else if(camera->flags&0x18)
            {
                if(HasPlayerCameraAnimation(&camera->animationIds[9])){RetireAnimationVmById(camera->animationIds[9]);camera->animationIds[9]=0;}
                if(!camera->animationIds[10])camera->animationIds[10]=SpawnDocumentAnimation(g_PlayerCameraHud->document,0x21,0,0,0);
                if(camera->flags&0x80)SetAnimationInterruptById(camera->animationIds[0],8);
                else SetAnimationInterruptById(camera->animationIds[0],3);
                SetAnimationInterruptById(camera->animationIds[1],3);
                camera->flags&=~0x18u;
                InterruptCameraVms(camera,3);
                TintCameraVm(&camera->animationIds[0],0xff);
            }
        }
        if(g_SceneRefresh->suppressed)break;
        if(g_PlayerCameraInput.pressed&1)camera->shutterArmed=1;
        else if(!(g_PlayerCameraInput.current&1))camera->shutterArmed=0;
        else if(g_PlayerCameraInput.current&4)camera->shutterArmed=1;
        if(camera->flags&2)break;
        if(!(camera->charge>=1.0f))break;
        {
            unsigned char input=static_cast<unsigned char>(g_PlayerCameraInput.current);
            if(!(input&1) && PlayerCameraInputDirection()>8)break;
            if(input&4 || !camera->shutterArmed)break;
            if(camera->shotCount<=4 && !(g_PlayerCameraInput.pressed&1) && PlayerCameraInputDirection()>8)break;
        }
        BeginPlayerCameraShot(camera);camera->flags|=4;
aiming:
        {
            float angle=static_cast<float>(PlayerCameraAngleToPlayer(&camera->center)+static_cast<double>(0.3926991f));
            if(angle<0.0f)angle=static_cast<float>(angle+static_cast<double>(6.2831855f));
            InitializeDocumentAnimation(&g_PlayerSystem->vm,g_PlayerSystem->document,5);
            int sprite=24-static_cast<int>(angle/static_cast<double>(-0.7853982f));
            SelectPlayerCameraSprite(&g_PlayerSystem->vm,g_PlayerSystem->document,sprite);
            if(PlayerCameraHasTarget(camera,0,0,0,0))
            {
                if(!(camera->flags&0x40))
                {
                    if(!(g_SceneController->flags&0x200))g_BulletSoundPlayer.Play(0x3f);
                    camera->flags|=0x40;
                }
                if(!(camera->flags&4))
                {
                    TintCameraVm(&camera->animationIds[0],0x20);
                    SetAnimationInterruptById(camera->animationIds[2],2);
                    SetAnimationInterruptById(camera->animationIds[3],2);
                    SetAnimationInterruptById(camera->animationIds[4],2);
                    SetAnimationInterruptById(camera->animationIds[5],2);
                    SetAnimationInterruptById(camera->animationIds[6],2);
                    camera->flags|=4;
                }
            }
            else
            {
                camera->flags&=~0x40u;
                if(camera->flags&4)
                {
                    TintCameraVm(&camera->animationIds[0],0xff);
                    SetAnimationInterruptById(camera->animationIds[2],3);
                    SetAnimationInterruptById(camera->animationIds[3],3);
                    SetAnimationInterruptById(camera->animationIds[4],3);
                    SetAnimationInterruptById(camera->animationIds[5],3);
                    SetAnimationInterruptById(camera->animationIds[6],3);
                    camera->flags&=~4u;
                }
            }
            if(camera->charge>=0.35f)
            {
                g_AnimationTimeScale=0.25f;
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_StageScript)+0x27b4)=-1;
            }
            else
            {
                float fraction=static_cast<float>((static_cast<double>(0.35f)-camera->charge)/static_cast<double>(0.35f));
                g_AnimationTimeScale=static_cast<float>(fraction*0.75+0.25);
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_StageScript)+0x27b4)=-1;
            }
        }
        break;
    case 4:
        camera->charge=0.0f;
        if(FindAnimationVm(g_AnimationManager,camera->animationIds[0]))
        {
            SetAnimationInterruptById(camera->animationIds[0],1);
            SetAnimationInterruptById(camera->animationIds[1],1);
            camera->animationIds[1]=0;
        }
        camera->animationIds[0]=0;
        break;
    }
    UpdatePlayerCameraAnimations(camera);
    AdvanceStageTimer(&camera->stateTime);
    AdvanceStageTimer(&camera->readyTime);
}
