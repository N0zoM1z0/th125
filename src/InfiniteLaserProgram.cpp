#include "InfiniteLaserProgram.hpp"

namespace
{
struct InfiniteProgramMotion
{
    unsigned char unknown000[0xc];
    int state;
    unsigned char unknown010[0x42c - 0x10];
    int cursor;
    unsigned int activeActions;
    unsigned char unknown434[0x18];
    int protection;
};
struct InfiniteProgramSettings
{
    unsigned char unknown000[0x4ac];
    BulletTransformRecord commands[18];
};
typedef char InfiniteProgramCursorOffset[(offsetof(InfiniteProgramMotion, cursor) == 0x42c) ? 1 : -1];
typedef char InfiniteProgramProtectionOffset[(offsetof(InfiniteProgramMotion, protection) == 0x44c) ? 1 : -1];
typedef char InfiniteProgramCommandsOffset[(offsetof(InfiniteProgramSettings, commands) == 0x4ac) ? 1 : -1];
}

void InfiniteLaserProgramView::AdvanceProgram()
{
    InfiniteProgramMotion &motion = *reinterpret_cast<InfiniteProgramMotion *>(this);
    InfiniteProgramSettings &settings = *reinterpret_cast<InfiniteProgramSettings *>(this);
    while (motion.cursor < 18)
    {
        int index = motion.cursor;
        BulletTransformRecord *command = &settings.commands[index];
        const unsigned int &kind = settings.commands[index].kind;
        if (!kind || (!command->allowWhileActive && motion.activeActions))
            return;
        if (kind == 0x80000000u)
        {
            ++motion.cursor;
            continue;
        }
        switch (kind)
        {
        case 0x200:
            motion.protection = command->argument0;
            ++motion.cursor;
            break;
        case 0x2000:
            motion.state = 3;
            ++motion.cursor;
            break;
        case 0x10000000:
            if (command->argument0)
            {
                body.flags = (body.flags & ~0xc0u) | 0x20u;
                ++motion.cursor;
            }
            else
            {
                body.flags &= ~0xe0u;
                ++motion.cursor;
            }
            break;
        default:
            ++motion.cursor;
            break;
        }
    }
}
