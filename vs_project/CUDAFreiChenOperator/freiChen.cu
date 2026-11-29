#include <windows.h>
#include "freiChen.cuh"
#include "kernel.cuh"


extern "C" frei_chen_data* __cdecl calculate_frei_chen(frei_chen_data* data_operator)
{
    if (data_operator == nullptr || data_operator->image_src == nullptr ||
        data_operator->image_edge == nullptr || data_operator->image_line == nullptr ||
        data_operator->image_angle == nullptr || data_operator->threads_x == 0 || data_operator->threads_y == 0 ||
        data_operator->timerValueGPU == nullptr)
    {
        return nullptr;
    }

    if (cuda_operator_frei_chen(
        data_operator->image_src,
        data_operator->image_edge,
        data_operator->image_line,
        data_operator->image_angle,
        data_operator->width,
        data_operator->height,
        data_operator->min_energy,
        data_operator->threads_x,
        data_operator->threads_y,
        data_operator->timerValueGPU) == -1)
    {
        return nullptr;
    }

    return data_operator;
}