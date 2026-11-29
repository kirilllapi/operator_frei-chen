#include <windows.h>
#include "mapDirection.cuh"
#include "kernel.cuh"


extern "C" map_direction_data* __cdecl calculate_map_direction(map_direction_data* data_map)
{
    if (data_map == nullptr || data_map->image_src == nullptr ||
        data_map->angles == nullptr || data_map->width == 0 || data_map->height == 0 || data_map->blocks == 0 || data_map->threads_per_block == 0 || data_map->timerValueGPU == nullptr)
    {
        return nullptr;
    }

    if (cuda_create_map_direction(data_map->image_src, data_map->angles, data_map->width, data_map->height, data_map->blocks, data_map->threads_per_block, 
        data_map->timerValueGPU) == -1)
    {
        return nullptr;
    }

    return data_map;
}