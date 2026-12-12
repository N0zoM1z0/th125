void PrimeDeviceBackBuffers();
extern "C" void __stdcall DeviceBackBuffersProbe()
{
    PrimeDeviceBackBuffers();
}
