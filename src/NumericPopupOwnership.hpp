#pragma once
#include "AnimationCreation.hpp"
#include "CallbackTask.hpp"

struct NumericPopupEntry
{
    unsigned char digits[12];
    CameraVector position;
    unsigned int color;
    unsigned int unknown01c;
    CreatedAnimationTimerView time;
    unsigned int unknown034;
    unsigned char active, digitCount;
    unsigned char unknown03a[6];
};
typedef char NumericPopupEntrySize[(sizeof(NumericPopupEntry) == 0x40) ? 1 : -1];
typedef char NumericPopupActiveOffset[(offsetof(NumericPopupEntry, active) == 0x38) ? 1 : -1];
typedef char NumericPopupTimerOffset[(offsetof(NumericPopupEntry, time) == 0x20) ? 1 : -1];
// The active byte follows the timer and a four-byte field.
struct NumericPopupOwner
{
    unsigned int flags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    AnimationDocumentView *document;
    int cursor;
    CreatedAnimationVmView vm;
    NumericPopupEntry entries[13];
    NumericPopupOwner();
    ~NumericPopupOwner();
};
typedef char NumericPopupOwnerSize[(sizeof(NumericPopupOwner) == 0x814) ? 1 : -1];
typedef char NumericPopupEntriesOffset[(offsetof(NumericPopupOwner, entries) == 0x4d4) ? 1 : -1];
extern NumericPopupOwner *g_NumericPopupOwner;
int InitializeNumericPopup(NumericPopupOwner *owner);
NumericPopupOwner *CreateNumericPopup();
void DeleteNumericPopup();
int __fastcall NumericPopupTickCallback(void *context);
int __fastcall NumericPopupDrawCallback(void *context);
