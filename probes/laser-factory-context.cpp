int __stdcall CreateLaser(int kind, void *config);

extern "C" int __stdcall LaserFactoryProbe(int kind, void *config)
{
    return CreateLaser(kind, config);
}
