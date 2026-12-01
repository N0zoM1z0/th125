#pragma once

struct SceneMessageRectView { float left, top, right, bottom; };
void DrawSceneMessageRectangle(const SceneMessageRectView *rectangle, unsigned int color);
int __fastcall DrawSceneMessageBase(void *context);
int __fastcall DrawSceneMessage2(void *context);
int __fastcall DrawSceneMessage4(void *context);
int __fastcall DrawSceneMessage6(void *context);
int __fastcall DrawSceneMessage7(void *context);
