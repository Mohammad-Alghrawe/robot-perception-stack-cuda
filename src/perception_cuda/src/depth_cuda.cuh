#pragma once
#include <cstdint>

// CPU-callable function (implemented in .cu)
void computeMinDepthCUDA(
    const uint16_t* depth_cpu,
    int size,
    float* min_depth_m);

