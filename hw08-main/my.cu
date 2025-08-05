#include <cstdio>
#include <cuda_runtime.h>
#include "CudaAllocator.h"
#include "helper_cuda.h"
#include <cmath>
#include <vector>
#include <thrust/device_vector.h>  // 如果想用 thrust 也是没问题的
#include <thrust/universal_vector.h>
#include <thrust/device_ptr.h>

// 这是基于“边角料法”的，请把他改成基于“网格跨步循环”的：10 分
template <class Func>
__global__ void fill_sin(int n, Func func) {
    for (int i = blockDim.x * blockIdx.x + threadIdx.x; i < n; i += blockDim.x * gridDim.x) {
        func(i);
    }
}

template <class Func>
__global__ void filter_positive(int n, Func func) {
    for (int i = blockDim.x * blockIdx.x + threadIdx.x; i < n; i += blockDim.x * gridDim.x) {
        func(i);
    }
}

int main() {
    constexpr int n = 1<<24;
    
    thrust::universal_vector<int> arr(n);
    thrust::universal_vector<int> res(n);
    thrust::universal_vector<int> counter(1);

    // fill_sin 改成“网格跨步循环”以后，这里三重尖括号里的参数如何调整？10 分
    // 答：可以适当减少些板块的数量，设置为固定值
    // 获取裸指针并传递给核函数
    // int* arr_ptr = thrust::raw_pointer_cast(arr.data());
    // int* res_ptr = thrust::raw_pointer_cast(res.data());
    // int* counter_ptr = thrust::raw_pointer_cast(counter.data());
    fill_sin<<<128, 1024>>>(n, [arr = arr.data()] __device__ (int i) {
        arr[i] = sinf(i);
    });

    cudaDeviceSynchronize();
    // 这里的“边角料法”对于不是 1024 整数倍的 n 会出错，为什么？请修复：10 分
    int nblocks = (n + 1024 - 1) / 1024;
    filter_positive<<<nblocks, 1024>>>(n, [counter = counter.data(), res = res.data(), arr = arr.data()] __device__ (int i) {
        if (arr[i] >= 0) {
            // 这里有什么问题？请改正：10 分
            int loc = *counter;
            atomicAdd(&counter[0], 1);
            res[loc] = n;
        }
    });

    // 这里 CPU 访问数据前漏了一步什么操作？请补上：10 分
    checkCudaErrors(cudaDeviceSynchronize());

    // for (int i = 0; i < 20; i ++)
    //     printf("%d\n", arr[i]);

    if (counter[0] <= n / 50) {
        printf("Result too short! %d <= %d\n", counter[0], n / 50);
        return -1;
    }
    for (int i = 0; i < counter[0]; i++) {
        if (res[i] < 0) {
            printf("Wrong At %d: %d < 0\n", i, res[i]);
            return -1;  // 突然想起了ICPC有一年队名叫“蓝翔WA掘机”的，笑不活了:)
        }
    }

    printf("All Correct!\n");  // 还有个队名叫“AC自动机”的，和隔壁“WAWA大哭”对标是吧:)
    return 0;
}
