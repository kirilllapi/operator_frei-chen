#include <windows.h>
#include "freiChen.cuh"
#include "kernel.cuh"

extern "C" void* __cdecl calculate(void* image)
{
    frei_chen_data* im = (frei_chen_data*)image;

    if (im == nullptr || im->src == nullptr ||
        im->edge == nullptr || im->line == nullptr ||
        im->angle == nullptr)
    {
        return NULL;
    }

    if (calc(
        im->src,
        im->edge,
        im->line,
        im->angle,
        im->width,
        im->height,
        im->min_energy
    ) == -1)
    {
        return NULL;
    }

    return im;
}


BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD ul_reason_for_call,
    LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }

    return TRUE;
}