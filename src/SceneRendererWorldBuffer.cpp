#include "SceneRendererWorldBuffer.hpp"
#include "MainRuntime.hpp"
#include <string.h>

void __cdecl InitializeSceneRendererWorldBuffer()
{
    SceneWorldQuadBufferView *renderer=reinterpret_cast<SceneWorldQuadBufferView *>(g_AnimationManager);
    renderer->quad[0].position.x=renderer->quad[2].position.x=-128.0f;
    renderer->quad[2].position.y=renderer->quad[3].position.y=renderer->quad[1].position.x=renderer->quad[3].position.x=128.0f;
    renderer->quad[0].position.y=renderer->quad[1].position.y=-128.0f;
    renderer->quad[0].position.z=renderer->quad[1].position.z=renderer->quad[2].position.z=renderer->quad[3].position.z=0.0f;
    renderer->quad[0].u=renderer->quad[2].u=0.0f;
    renderer->quad[2].v=renderer->quad[3].v=renderer->quad[1].u=renderer->quad[3].u=1.0f;
    renderer->quad[0].v=renderer->quad[1].v=0.0f;
    g_WorldQuadTemplate[0].position=renderer->quad[0].position;
    g_WorldQuadTemplate[1].position=renderer->quad[1].position;
    g_WorldQuadTemplate[2].position=renderer->quad[2].position;
    g_WorldQuadTemplate[3].position=renderer->quad[3].position;
    IDirect3DDevice9 *device=static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
    g_WorldQuadTemplate[0].u=renderer->quad[0].u;g_WorldQuadTemplate[0].v=renderer->quad[0].v;
    g_WorldQuadTemplate[1].u=renderer->quad[1].u;g_WorldQuadTemplate[1].v=renderer->quad[1].v;
    g_WorldQuadTemplate[2].u=renderer->quad[2].u;g_WorldQuadTemplate[2].v=renderer->quad[2].v;
    g_WorldQuadTemplate[3].u=renderer->quad[3].u;g_WorldQuadTemplate[3].v=renderer->quad[3].v;
    device->CreateVertexBuffer(
        sizeof(renderer->quad),0,D3DFVF_XYZ|D3DFVF_TEX1,D3DPOOL_MANAGED,&renderer->worldVertices,0);
    void *data;
    renderer->worldVertices->Lock(0,0,&data,0);
    memcpy(data,renderer->quad,sizeof(renderer->quad));
    renderer->worldVertices->Unlock();
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetStreamSource(
        0,renderer->worldVertices,0,sizeof(SceneWorldQuadVertex));
}

void __cdecl ReleaseSceneRendererWorldBuffer()
{
    SceneWorldQuadBufferView *renderer=reinterpret_cast<SceneWorldQuadBufferView *>(g_AnimationManager);
    if(renderer->worldVertices)
    {
        renderer->worldVertices->Release();
        renderer->worldVertices=0;
    }
}
