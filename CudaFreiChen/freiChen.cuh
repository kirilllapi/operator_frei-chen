#pragma once

struct frei_chen_data
{
    const unsigned char* src;
    unsigned char* edge;
    unsigned char* line;
    double* angle;

    unsigned int width;
    unsigned int height;

    float min_energy;
};

#ifdef FREICHEN_BUILD_DLL
#define FREICHEN_API __declspec(dllexport)
#else
#define FREICHEN_API __declspec(dllimport)
#endif

extern "C"
{
    FREICHEN_API void* __cdecl calculate(void* image);
}