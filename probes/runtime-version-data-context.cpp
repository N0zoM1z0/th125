int LoadRuntimeVersionData();

extern "C" int __stdcall RuntimeVersionDataProbe()
{
    return LoadRuntimeVersionData();
}
