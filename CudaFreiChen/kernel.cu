#include "kernel.cuh"
#include "cuda.h"
#include "cuda_runtime.h"
#include "device_launch_parameters.h"

#define SQRT2 1.4142135624f
#define K_G   0.35355339f
#define K_L   0.5f
#define K_LP  0.16666667f
#define K_AVG 0.33333333f


// Маски Frei-Chen в памяти GPU
__constant__ float device_v[9][9];


// Маски Frei-Chen на CPU
static const float v[9][9] = {

    // W1
    {
         K_G * 1.0f,  K_G * SQRT2,  K_G * 1.0f,
         K_G * 0.0f,  K_G * 0.0f,   K_G * 0.0f,
        -K_G * 1.0f, -K_G * SQRT2, -K_G * 1.0f
    },

    // W2
    {
        K_G * 1.0f,    K_G * 0.0f, -K_G * 1.0f,
        K_G * SQRT2,   K_G * 0.0f, -K_G * SQRT2,
        K_G * 1.0f,    K_G * 0.0f, -K_G * 1.0f
    },

    // W3
    {
         K_G * 0.0f,   -K_G * 1.0f,  K_G * SQRT2,
         K_G * 1.0f,    K_G * 0.0f, -K_G * 1.0f,
        -K_G * SQRT2,   K_G * 1.0f,  K_G * 0.0f
    },

    // W4
    {
         K_G * SQRT2,  -K_G * 1.0f,  K_G * 0.0f,
        -K_G * 1.0f,    K_G * 0.0f,  K_G * 1.0f,
         K_G * 0.0f,    K_G * 1.0f, -K_G * SQRT2
    },

    // W5
    {
         K_L * 0.0f,  K_L * 1.0f,  K_L * 0.0f,
        -K_L * 1.0f,  K_L * 0.0f, -K_L * 1.0f,
         K_L * 0.0f,  K_L * 1.0f,  K_L * 0.0f
    },

    // W6
    {
        -K_L * 1.0f,  K_L * 0.0f,  K_L * 1.0f,
         K_L * 0.0f,  K_L * 0.0f,  K_L * 0.0f,
         K_L * 1.0f,  K_L * 0.0f, -K_L * 1.0f
    },

    // W7
    {
         K_LP * 1.0f, -K_LP * 2.0f,  K_LP * 1.0f,
        -K_LP * 2.0f,  K_LP * 4.0f, -K_LP * 2.0f,
         K_LP * 1.0f, -K_LP * 2.0f,  K_LP * 1.0f
    },

    // W8
    {
        -K_LP * 2.0f,  K_LP * 1.0f, -K_LP * 2.0f,
         K_LP * 1.0f,  K_LP * 4.0f,  K_LP * 1.0f,
        -K_LP * 2.0f,  K_LP * 1.0f, -K_LP * 2.0f
    },

    // W9
    {
        K_AVG, K_AVG, K_AVG,
        K_AVG, K_AVG, K_AVG,
        K_AVG, K_AVG, K_AVG
    }
};


// CUDA-ядро Frei-Chen
__global__ void kernel(const unsigned char* src, unsigned char* dst_edge, unsigned char* dst_line, double* angle_image, int width, int height, float min_energy)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width - 2 || y >= height - 2)
        return;

    float s[9] = { 0.0f };
    float b[9];

    float total_energy = 0.0f;

    // Читаем окно 3x3
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            b[i * 3 + j] = (float)src[(y + i) * width + (x + j)];
        }
    }

    // Свёртка с девятью масками
    for (int k = 0; k < 9; k++)
    {
        for (int n = 0; n < 9; n++)
        {
            s[k] += device_v[k][n] * b[n];
        }

        total_energy += s[k] * s[k];
    }

    float energy_edge =
        s[0] * s[0] + s[1] * s[1] +
        s[2] * s[2] + s[3] * s[3];

    float energy_line =
        s[4] * s[4] + s[5] * s[5] +
        s[6] * s[6] + s[7] * s[7];

    float stat_edge = 0.0f;
    float stat_line = 0.0f;

    if (total_energy > min_energy)
    {
        stat_edge = energy_edge / total_energy;
        stat_line = energy_line / total_energy;
    }

    if (stat_edge > 1.0f) stat_edge = 1.0f;
    if (stat_line > 1.0f) stat_line = 1.0f;

    if (stat_edge < 0.12f) stat_edge = 0.0f;
    if (stat_line < 0.12f) stat_line = 0.0f;

    // Учитываем смещение окна 3x3
    int index = (y + 1) * width + (x + 1);

    dst_edge[index] = (unsigned char)(stat_edge * 255.0f);
    dst_line[index] = (unsigned char)(stat_line * 255.0f);

    // Градиент и угол
    float gx = -s[1];
    float gy = s[0];

    angle_image[index] = (double)atan2f(gy, gx);
}


// Вычисления на GPU
int calc(const unsigned char* srcImage, unsigned char* dstEdgeImage, unsigned char* dstLineImage, double* angleImage, int width, int height, float min_energy)
{
    if (srcImage == nullptr || dstEdgeImage == nullptr ||
        dstLineImage == nullptr || angleImage == nullptr ||
        width < 3 || height < 3)
    {
        return -1;
    }

    size_t image_size = (size_t)width * height * sizeof(unsigned char);
    size_t angle_size = (size_t)width * height * sizeof(double);

    unsigned char* dev_src = nullptr;
    unsigned char* dev_edge = nullptr;
    unsigned char* dev_line = nullptr;
    double* dev_angle = nullptr;

    cudaError_t error = cudaSuccess;

    // Выделение памяти GPU
    error = cudaMalloc((void**)&dev_src, image_size);
    if (error != cudaSuccess) goto cleanup;

    error = cudaMalloc((void**)&dev_edge, image_size);
    if (error != cudaSuccess) goto cleanup;

    error = cudaMalloc((void**)&dev_line, image_size);
    if (error != cudaSuccess) goto cleanup;

    error = cudaMalloc((void**)&dev_angle, angle_size);
    if (error != cudaSuccess) goto cleanup;

    // Копирование исходного изображения
    error = cudaMemcpy(dev_src, srcImage, image_size, cudaMemcpyHostToDevice);

    if (error != cudaSuccess) goto cleanup;

    // Инициализация выходных массивов
    error = cudaMemset(dev_edge, 0, image_size);
    if (error != cudaSuccess) goto cleanup;

    error = cudaMemset(dev_line, 0, image_size);
    if (error != cudaSuccess) goto cleanup;

    error = cudaMemset(dev_angle, 0, angle_size);
    if (error != cudaSuccess) goto cleanup;

    // Копирование масок в память GPU
    error = cudaMemcpyToSymbol(device_v, v, sizeof(v));
    if (error != cudaSuccess) goto cleanup;

    // Сетка потоков
    dim3 threads(16, 16);
    dim3 blocks((width + threads.x - 1) / threads.x, (height + threads.y - 1) / threads.y);

    kernel << <blocks, threads >> > (dev_src, dev_edge, dev_line, dev_angle, width, height, min_energy);

    error = cudaGetLastError();
    if (error != cudaSuccess) goto cleanup;

    error = cudaDeviceSynchronize();
    if (error != cudaSuccess) goto cleanup;

    // Возвращаем результаты на CPU
    error = cudaMemcpy(dstEdgeImage, dev_edge, image_size, cudaMemcpyDeviceToHost);

    if (error != cudaSuccess) goto cleanup;

    error = cudaMemcpy(dstLineImage, dev_line, image_size, cudaMemcpyDeviceToHost);

    if (error != cudaSuccess) goto cleanup;

    error = cudaMemcpy(angleImage, dev_angle, angle_size, cudaMemcpyDeviceToHost);

cleanup:

    if (dev_src != nullptr) cudaFree(dev_src);
    if (dev_edge != nullptr) cudaFree(dev_edge);
    if (dev_line != nullptr) cudaFree(dev_line);
    if (dev_angle != nullptr) cudaFree(dev_angle);

    return (error == cudaSuccess) ? 0 : -1;
}