#pragma once

struct frei_chen_data
{
    const unsigned char* image_src;
    unsigned char* image_edge;
    unsigned char* image_line;
    double* image_angle;

    unsigned int width;
    unsigned int height;

    float min_energy;

    int threads_x;
    int threads_y;

	float* timerValueGPU;
};

#ifdef FREICHEN_BUILD_DLL
#define FREICHEN_API __declspec(dllexport)
#else
#define FREICHEN_API __declspec(dllimport)
#endif

extern "C"
{
    FREICHEN_API frei_chen_data* __cdecl calculate_frei_chen(frei_chen_data*);
}