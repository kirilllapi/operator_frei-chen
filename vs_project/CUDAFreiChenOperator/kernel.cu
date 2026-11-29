#include "kernel.cuh"
#include "cuda.h"
#include "cuda_runtime.h"
#include "device_launch_parameters.h"

#include <time.h>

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
__global__ void kernel_frei_chen(const unsigned char* src, unsigned char* dst_edge, unsigned char* dst_line, double* angle_image, int width, int height, float min_energy)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    int z = threadIdx.z;

    extern __shared__ float s[];
    
    float sk = 0.0f;

    if (x < width - 2 && y < height - 2)
    {
        float b[9];

        // Читаем окно 3x3
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                b[i * 3 + j] = (float)src[(y + i) * width + (x + j)];
            }
        }

        // Свёртка с одной маской
        for (int n = 0; n < 9; n++)
        {
            sk += device_v[z][n] * b[n];
        }

        s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + z] = sk;
    }

    __syncthreads();


    if (x < width - 2 && y < height - 2 && z == 0)
    {
        float total_energy = 0.0f;

        for (int k = 0; k < 9; k++)
        {
            total_energy += s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + k] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + k];
        }

        float energy_edge = s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 0] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 0] +
                            s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 1] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 1] +
                            s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 2] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 2] +
                            s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 3] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 3];

        float energy_line = s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 4] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 4] +
                            s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 5] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 5] +
                            s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 6] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 6] +
                            s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 7] * s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 7];

        float stat_edge = 0.0f;
        float stat_line = 0.0f;

        if (total_energy > min_energy)
        {
            stat_edge = energy_edge / total_energy;
            stat_line = energy_line / total_energy;
        }

        if (stat_edge > 1.0f) stat_edge = 1.0f;
        if (stat_line > 1.0f) stat_line = 1.0f;


        dst_edge[(y + 1) * width + (x + 1)] = (unsigned char)(stat_edge * 255.0f);
        dst_line[(y + 1) * width + (x + 1)] = (unsigned char)(stat_line * 255.0f);

        // Градиент и угол
        float gx = -s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 1];
        float gy = s[(threadIdx.y * blockDim.x + threadIdx.x) * 9 + 0];

        angle_image[(y + 1) * width + (x + 1)] = (double)atan2f(gy, gx);
    }
}

__global__ void kernel_direction_map(unsigned char* image_map, const double* angles, int width, int height, int count_x, int count_y)
{
    int step = 3;
    int length = 2;

    int ix = blockIdx.x * blockDim.x + threadIdx.x;
    int iy = blockIdx.y * blockDim.y + threadIdx.y;

    if (ix >= count_x || iy >= count_y)
        return;

    int x = ix * step;
    int y = iy * step;

    int x1 = x + 1;
    int y1 = y + 1;

    double angle = angles[y1 * width + x1];

    int x2 = x1 + (int)(cos(angle) * length);
    int y2 = y1 - (int)(sin(angle) * length);

    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int error = dx - dy;

    for (;;)
    {
        if (x1 >= 0 && x1 < width && y1 >= 0 && y1 < height)
        {
            image_map[y1 * width + x1] = 255;
        }

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * error;

        if (e2 > -dy)
        {
            error -= dy;
            x1 += sx;
        }

        if (e2 < dx)
        {
            error += dx;
            y1 += sy;
        }
    }
}



int cuda_create_map_direction(unsigned char* dstMapImage, double* angles, int width, int height, int threads_x, int threads_y, float* timerValueGPU)
{

    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);
    *timerValueGPU = 0.0f;


    size_t image_size = (size_t)width * height * sizeof(unsigned char);
    size_t angle_size = (size_t)width * height * sizeof(double);

    unsigned char* dev_map = nullptr;
    double* dev_angle = nullptr;

    cudaError_t error = cudaSuccess;


	int step = 3;

    int count_x = (width - step) / step + 1;
    int count_y = (height - step) / step + 1;

    dim3 threads(threads_x, threads_y);
    dim3 blocks(
        (count_x + threads.x - 1) / threads.x,
        (count_y + threads.y - 1) / threads.y
    );

    // Сетка потоков
    error = cudaMalloc((void**)&dev_map, image_size);
    if (error != cudaSuccess) goto cleanup;

    error = cudaMalloc((void**)&dev_angle, angle_size);
    if (error != cudaSuccess) goto cleanup;

    // Инициализация карты чёрным цветом
    error = cudaMemset(dev_map, 0, image_size);
    if (error != cudaSuccess) goto cleanup;

    // Копирование углов на GPU
    error = cudaMemcpy(dev_angle, angles, angle_size, cudaMemcpyHostToDevice);
    if (error != cudaSuccess) goto cleanup;

    cudaEventRecord(start, 0);

    // Построение карты направлений
    kernel_direction_map <<<blocks, threads>>> (dev_map, dev_angle, width, height, count_x, count_y);

    cudaEventRecord(stop, 0);
    cudaEventSynchronize(stop);
    cudaEventElapsedTime(timerValueGPU, start, stop);

    error = cudaGetLastError();
    if (error != cudaSuccess) goto cleanup;

    error = cudaDeviceSynchronize();
    if (error != cudaSuccess) goto cleanup;

    // Возвращаем карту направлений на CPU
    error = cudaMemcpy(dstMapImage, dev_map, image_size, cudaMemcpyDeviceToHost);

cleanup:

    if (dev_map != nullptr) cudaFree(dev_map);
    if (dev_angle != nullptr) cudaFree(dev_angle);

    if (start != nullptr) cudaEventDestroy(start);
    if (stop != nullptr) cudaEventDestroy(stop);

    return (error == cudaSuccess) ? 0 : -1;
}


// Вычисления на GPU
int cuda_operator_frei_chen(const unsigned char* srcImage, unsigned char* dstEdgeImage, unsigned char* dstLineImage, 
                            double* angleImage, int width, int height, float min_energy, int threads_x, int threads_y, float* timerValueGPU)
{

    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);
    *timerValueGPU = 0.0f;

    size_t image_size = (size_t)width * height * sizeof(unsigned char);
    size_t angle_size = (size_t)width * height * sizeof(double);

    unsigned char* dev_src = nullptr;
    unsigned char* dev_edge = nullptr;
    unsigned char* dev_line = nullptr;
    double* dev_angle = nullptr;

    cudaError_t error = cudaSuccess;

	int threads_z = 9; // Количество масок Frei-Chen
    dim3 threads(threads_x, threads_y, threads_z);
    dim3 grid((width - 2 + threads.x - 1) / threads.x,(height - 2 + threads.y - 1) / threads.y, 1);

    size_t shared_size = threads_x * threads_y * threads_z * sizeof(float);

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
  
    cudaEventRecord(start, 0);

    kernel_frei_chen <<<grid, threads, shared_size>>> (dev_src, dev_edge, dev_line, dev_angle, width, height, min_energy);

    cudaEventRecord(stop, 0);
    cudaEventSynchronize(stop);
    cudaEventElapsedTime(timerValueGPU, start, stop);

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

    if (start != nullptr) cudaEventDestroy(start);
    if (stop != nullptr) cudaEventDestroy(stop);

    return (error == cudaSuccess) ? 0 : -1;
}