#include "SoundTest.hpp"
#include "DebugText.hpp"

int __stdcall DrawSoundTest(SoundTestView *self)
{
    CameraVector position;
    position.x = 0;
    position.y = 0;
    position.z = 0;
    g_DebugTextManager->Print(&position, "Sound Test\n");
    switch (self->mode)
    {
    case 1:
        position.x = 42.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        g_DebugTextManager->Print(&position, "S.E. %d", self->soundIndex);
        position.y = 26.0f;
        g_DebugTextManager->Print(&position, "Quit");
        position.x = 32.0f;
        position.y = static_cast<float>(self->selection * 10.0 + 16.0);
        g_DebugTextManager->Print(&position, ">");
        g_DebugTextManager->color = 0xffffffff;
        break;
    }
    return 1;
}
