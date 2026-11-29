#include "informationDevice.cuh"
#include "cuda_runtime.h"

extern "C" information_device_data* __cdecl get_information_device()
{
    int device = 0;
    cudaDeviceProp properties;

    if (cudaGetDevice(&device) != cudaSuccess)
        return nullptr;

    if (cudaGetDeviceProperties(&properties, device) != cudaSuccess)
        return nullptr;

    information_device_data* device_data = new information_device_data;

    device_data->threads_x = properties.maxThreadsDim[0];
    device_data->threads_y = properties.maxThreadsDim[1];
    device_data->max_threads_per_block = properties.maxThreadsPerBlock;

    return device_data;
}