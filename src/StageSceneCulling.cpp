#include "StageSceneObjects.hpp"

extern "C" D3DMATRIX *WINAPI D3DXMatrixTranslation(D3DMATRIX *,float,float,float);
extern "C" CameraVector *WINAPI D3DXVec3ProjectArray(CameraVector *,unsigned int,
    const CameraVector *,unsigned int,const D3DVIEWPORT9 *,const D3DMATRIX *,
    const D3DMATRIX *,const D3DMATRIX *,unsigned int);

static __forceinline void ExtendStageBounds(const CameraVector &point,
    float &smallestX,float &largestX,float &smallestY,float &largestY)
{
    if(point.z>=0.0f && point.z<=1.0f)
    {
        if(point.x<smallestX) smallestX=point.x;
        if(point.x>largestX) largestX=point.x;
        if(point.y<smallestY) smallestY=point.y;
        if(point.y>largestY) largestY=point.y;
    }
}
int __stdcall CullStageSceneObject(const StageSceneObjectView *object,
    const CameraVector *offset,float maxDistanceSquared,const StageOverlayCameraView *camera)
{
    CameraVector worldCenter;
    worldCenter.x = offset->x+object->position.x;
    worldCenter.y = object->position.y+offset->y;
    worldCenter.z = object->position.z+offset->z;
    const RuntimeCameraView &vectors = camera->view;
    CameraVector eye;
    eye.x = vectors.eyeOffset.x+vectors.position.x;
    eye.y = vectors.eyeOffset.y+vectors.position.y;
    eye.z = vectors.eyeOffset.z+vectors.position.z;
    CameraVector delta;
    delta.x = worldCenter.x-eye.x;
    delta.y = worldCenter.y-eye.y;
    delta.z = worldCenter.z-eye.z;
    float distanceSquared=static_cast<float>(delta.x*delta.x+delta.y*delta.y+delta.z*delta.z);
    if(distanceSquared>maxDistanceSquared) return 1;

    const double half=0.5;
    CameraVector halfExtents;
    halfExtents.x = static_cast<float>(object->extents.x*half);
    halfExtents.y = static_cast<float>(object->extents.y*half);
    halfExtents.z = static_cast<float>(object->extents.z*half);
    float maxX=static_cast<float>(halfExtents.x+object->position.x);
    float maxY=static_cast<float>(halfExtents.y+object->position.y);
    float maxZ=static_cast<float>(halfExtents.z+object->position.z);
    float minX=static_cast<float>(object->position.x-halfExtents.x);
    float minY=static_cast<float>(object->position.y-halfExtents.y);
    float minZ=static_cast<float>(object->position.z-halfExtents.z);
    CameraVector corners[16];
    corners[0].x = maxX;
    corners[0].y = maxY;
    corners[0].z = maxZ;
    corners[1].x = maxX;
    corners[1].y = maxY;
    corners[1].z = minZ;
    corners[2].x = maxX;
    corners[2].y = minY;
    corners[2].z = maxZ;
    corners[3].x = maxX;
    corners[3].y = minY;
    corners[3].z = minZ;
    corners[4].x = minX;
    corners[4].y = maxY;
    corners[4].z = maxZ;
    corners[5].x = minX;
    corners[5].y = maxY;
    corners[5].z = minZ;
    corners[6].x = minX;
    corners[6].y = minY;
    corners[6].z = maxZ;
    corners[7].x = minX;
    corners[7].y = minY;
    corners[7].z = minZ;
    corners[8].x = object->position.x;
    corners[8].y = minY;
    corners[8].z = minZ;
    corners[9].x = object->position.x;
    corners[9].y = maxY;
    corners[9].z = minZ;
    corners[10].x = object->position.x;
    corners[10].y = minY;
    corners[10].z = maxZ;
    corners[11].x = object->position.x;
    corners[11].y = maxY;
    corners[11].z = maxZ;
    corners[12].x = object->position.x;
    corners[12].y = minY;
    corners[12].z = object->position.z;
    corners[13].x = object->position.x;
    corners[13].y = maxY;
    corners[13].z = object->position.z;
    corners[14].x = object->position.x;
    corners[14].y = minY;
    corners[14].z = static_cast<float>(object->position.z-halfExtents.z*half);
    corners[15].x = object->position.x;
    corners[15].y = maxY;
    corners[15].z = static_cast<float>(object->position.z+halfExtents.z*half);
    D3DMATRIX translation;
    translation._12=translation._13=translation._14=translation._21=
    translation._23=translation._24=translation._31=translation._32=
    translation._34=translation._41=translation._42=translation._43=0.0f;
    translation._11=translation._22=translation._33=translation._44=1.0f;
    D3DXMatrixTranslation(&translation,offset->x,offset->y,offset->z);
    CameraVector projected[16];
    D3DXVec3ProjectArray(projected,sizeof(CameraVector),corners,sizeof(CameraVector),
        &camera->view.viewport,&camera->view.projection,&camera->view.view,&translation,16);
    float smallestX=520.0f,largestX=120.0f,smallestY=472.0f,largestY=8.0f;
    for(int group=0;group<4;++group)
    {
        ExtendStageBounds(projected[group*4],smallestX,largestX,smallestY,largestY);
        ExtendStageBounds(projected[group*4+1],smallestX,largestX,smallestY,largestY);
        ExtendStageBounds(projected[group*4+2],smallestX,largestX,smallestY,largestY);
        ExtendStageBounds(projected[group*4+3],smallestX,largestX,smallestY,largestY);
    }
    if(largestX>=128.0f && smallestX<=512.0f && largestY>=16.0f && smallestY<=464.0) return 0;
    return 1;
}
