#pragma once
#include <stddef.h>

struct PbgResFileRuntimeView
{
    const unsigned int *vtable;
    unsigned int unknown004, unknown008, unknown00c;
    PbgResFileRuntimeView *DestroyAndMaybeDelete(unsigned int flags);
};
typedef char PbgResFileRuntimeSize[(sizeof(PbgResFileRuntimeView)==0x10)?1:-1];

struct PbgResResourceRecordView
{
    unsigned int unknown00, unknown04;
    const char *filename;
    unsigned int unknown0c;
};
typedef char PbgResResourceRecordSize[(sizeof(PbgResResourceRecordView)==0x10)?1:-1];

extern int g_PbgResFileCount;
extern PbgResResourceRecordView g_PbgResFileEntries[];

PbgResResourceRecordView *__fastcall FindPbgResourceRecord(const char *filename);
void *__fastcall ReadPbgResourceByName(const char *filename);
unsigned int __fastcall GetPbgResourceSizeByName(const char *filename);
