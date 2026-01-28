#include "depth_cuda.cuh"
#include <cuda_runtime.h>
#include <stdint.h>

__global__ void minDepthKernelU16(
    const uint16_t* depth,
    unsigned int* min_out,
    int size)
{
    __shared__ unsigned int cache[256];

    int tid = threadIdx.x;
    int idx = blockIdx.x * blockDim.x + tid;

    unsigned int val = 0xFFFFFFFF;

    if (idx < size) {
        uint16_t d = depth[idx];
        if (d > 0)
            val = static_cast<unsigned int>(d);
    }

    cache[tid] = val;
    __syncthreads();

    for (int s = blockDim.x / 2; s > 0; s >>= 1) {
        if (tid < s && cache[tid + s] < cache[tid])
            cache[tid] = cache[tid + s];
        __syncthreads();
    }

    if (tid == 0)
        atomicMin(min_out, cache[0]);
}

// CPU-callable wrapper
void computeMinDepthCUDA(
    const uint16_t* depth_cpu,
    int size,
    float* min_depth_m)
{
    uint16_t* d_depth = nullptr;
    unsigned int* d_min = nullptr;
    unsigned int h_min = 0xFFFFFFFF;

    cudaMalloc(&d_depth, size * sizeof(uint16_t));
    cudaMalloc(&d_min, sizeof(unsigned int));

    cudaMemcpy(d_depth, depth_cpu,
               size * sizeof(uint16_t),
               cudaMemcpyHostToDevice);

    cudaMemcpy(d_min, &h_min,
               sizeof(unsigned int),
               cudaMemcpyHostToDevice);

    int threads = 256;
    int blocks = (size + threads - 1) / threads;

    minDepthKernelU16<<<blocks, threads>>>(d_depth, d_min, size);
    cudaDeviceSynchronize();

    cudaMemcpy(&h_min, d_min,
               sizeof(unsigned int),
               cudaMemcpyDeviceToHost);

    cudaFree(d_depth);
    cudaFree(d_min);

    *min_depth_m = static_cast<float>(h_min) / 1000.0f;
}

