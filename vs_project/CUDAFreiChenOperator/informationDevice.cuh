#pragma once

struct information_device_data
{
    int threads_x;
    int threads_y;
	int max_threads_per_block;
};

#ifdef FREICHEN_BUILD_DLL
#define FREICHEN_API __declspec(dllexport)
#else
#define FREICHEN_API __declspec(dllimport)
#endif

extern "C"
{
    FREICHEN_API information_device_data* __cdecl get_information_device();
}