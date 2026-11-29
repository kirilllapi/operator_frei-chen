#pragma once

struct map_direction_data
{
    unsigned char* image_src;
    double* angles;
    unsigned int width;
    unsigned int height;

    int blocks;
    int threads_per_block;

    float* timerValueGPU;
};

#ifdef FREICHEN_BUILD_DLL
#define FREICHEN_API __declspec(dllexport)
#else
#define FREICHEN_API __declspec(dllimport)
#endif

extern "C"
{
    FREICHEN_API map_direction_data* __cdecl calculate_map_direction(map_direction_data*);
}