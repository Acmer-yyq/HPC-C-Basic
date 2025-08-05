// 这是第07课的回家作业，主题是访存优化
// 录播见：https://www.bilibili.com/video/BV1gu41117bW
// 作业的回答推荐写在 ANSWER.md 方便老师批阅，也可在 PR 描述中
// 请晒出程序被你优化前后的运行结果（ticktock 的用时统计）
// 可以比较采用了不同的优化手段后，加速了多少倍，做成表格
// 如能同时贴出 CPU 核心数量，缓存大小等就最好了（lscpu 命令）
// 作业中有很多个问句，请通过注释回答问题，并改进其代码，以使其更快
// 并行可以用 OpenMP 也可以用 TBB

#include <iostream>
//#include <x86intrin.h>  // _mm 系列指令都来自这个头文件
//#include <xmmintrin.h>  // 如果上面那个不行，试试这个
#include "ndarray.h"
#include "wangsrng.h"
#include "ticktock.h"

// Matrix 是 YX 序的二维浮点数组：mat(x, y) = mat.data()[y * mat.shape(0) + x]
// using Matrix = ndarray<2, float>;
using Matrix = ndarray<2, float, 0, 0, AlignedAllocator<float, 4096>>;
// 注意：默认对齐到 64 字节，如需 4096 字节，请用 ndarray<2, float, AlignedAllocator<4096, float>>

static void matrix_randomize(Matrix &out) {
    TICK(matrix_randomize);
    size_t nx = out.shape(0);
    size_t ny = out.shape(1);

    // 这个循环为什么不够高效？如何优化？ 10 分
#pragma omp parallel for collapse(2)
    for (int x = 0; x < nx; x++) {
        for (int y = 0; y < ny; y++) {
            float val = wangsrng(x, y).next_float();
            out(x, y) = val;
        }
    }
    TOCK(matrix_randomize);
}

static void matrix_transpose(Matrix &out, Matrix const &in) {
    TICK(matrix_transpose);
    size_t nx = in.shape(0);
    size_t ny = in.shape(1);
    out.reshape(ny, nx);

    // 这个循环为什么不够高效？如何优化？ 15 分
#pragma omp parallel for collapse(2)
    for (int x = 0; x < nx; x++) {
        for (int y = 0; y < ny; y++) {
            out(y, x) = in(x, y);
        }
    }
    TOCK(matrix_transpose);
}

static void matrix_multiply(Matrix &out, Matrix const &lhs, Matrix const &rhs) {
    TICK(matrix_multiply);
    size_t nx = lhs.shape(0);
    size_t nt = lhs.shape(1);
    size_t ny = rhs.shape(1);
    if (rhs.shape(0) != nt) {
        std::cerr << "matrix_multiply: shape mismatch" << std::endl;
        throw;
    }
    out.reshape(nx, ny);

    // 这个循环为什么不够高效？如何优化？ 15 分
#pragma omp parallel for collapse(2)
    for (int y = 0; y < ny; y++) {
        for (int x = 0; x < nx; x++) {
            out(x, y) = 0;  // 有没有必要手动初始化？ 5 分
            for (int t = 0; t < nt; t++) {
                out(x, y) += lhs(x, t) * rhs(t, y);
            }
        }
    }
    TOCK(matrix_multiply);
}

// 求出 R^T A R
static void matrix_RtAR(Matrix &RtAR, Matrix const &R, Matrix const &A) {
    TICK(matrix_RtAR);
    // 这两个是临时变量，有什么可以优化的？ 5 分
    Matrix Rt, RtA;
    matrix_transpose(Rt, R);
    matrix_multiply(RtA, Rt, A);
    matrix_multiply(RtAR, RtA, R);
    TOCK(matrix_RtAR);
}

static float matrix_trace(Matrix const &in) {
    TICK(matrix_trace);
    float res = 0;
    size_t nt = std::min(in.shape(0), in.shape(1));
#pragma omp parallel for reduction(+:res)
    for (int t = 0; t < nt; t++) {
        res += in(t, t);
    }
    TOCK(matrix_trace);
    return res;
}

static void test_func(size_t n) {
    TICK(test_func);
    Matrix R(n, n);
    matrix_randomize(R);
    Matrix A(n, n);
    matrix_randomize(A);

    Matrix RtAR;
    matrix_RtAR(RtAR, R, A);

    std::cout << matrix_trace(RtAR) << std::endl;
    TOCK(test_func);
}

int main() {
    wangsrng rng;
    TICK(overall);
    for (int t = 0; t < 4; t++) {
        size_t n = 32 * (rng.next_uint64() % 16 + 24);
        std::cout << "t=" << t << ": n=" << n << std::endl;
        test_func(n);
    }
    TOCK(overall);
    return 0;
}

/*
t=0: n=1120
matrix_randomize: 0.0027141s
matrix_randomize: 0.001131s
matrix_transpose: 0.0052734s
matrix_multiply: 0.702751s
matrix_multiply: 0.687363s
matrix_RtAR: 1.39555s
matrix_trace: 8.8e-06s
1.75932e+08
test_func: 1.40366s
t=1: n=928
matrix_randomize: 0.0004735s
matrix_randomize: 0.000495s
matrix_transpose: 0.0007704s
matrix_multiply: 0.135183s
matrix_multiply: 0.139251s
matrix_RtAR: 0.275295s
matrix_trace: 0.0004946s
1.00156e+08
test_func: 0.278331s
t=2: n=1024
matrix_randomize: 0.0006486s
matrix_randomize: 0.0006284s
matrix_transpose: 0.0014741s
matrix_multiply: 0.298219s
matrix_multiply: 0.292519s
matrix_RtAR: 0.592326s
matrix_trace: 6.9e-06s
1.34324e+08
test_func: 0.594325s
t=3: n=1056
matrix_randomize: 0.0007623s
matrix_randomize: 0.0007139s
matrix_transpose: 0.001709s
matrix_multiply: 0.306955s
matrix_multiply: 0.31316s
matrix_RtAR: 0.621933s
matrix_trace: 4.42e-05s
1.47405e+08
test_func: 0.623938s
overall: 2.90159s
*/

/*
t=0: n=1120
matrix_randomize: 0.00338202s
matrix_randomize: 0.0027943s
matrix_transpose: 0.00389049s
matrix_multiply: 0.829823s
matrix_multiply: 0.721511s
matrix_RtAR: 1.55543s
matrix_trace: 9.42e-06s
1.75932e+08
test_func: 1.56659s
t=1: n=928
matrix_randomize: 0.000539001s
matrix_randomize: 0.000526874s
matrix_transpose: 0.000839144s
matrix_multiply: 0.139131s
matrix_multiply: 0.167117s
matrix_RtAR: 0.30723s
matrix_trace: 0.000962038s
1.00156e+08
test_func: 0.31097s
t=2: n=1024
matrix_randomize: 0.000714735s
matrix_randomize: 0.00087899s
matrix_transpose: 0.00189506s
matrix_multiply: 0.576924s
matrix_multiply: 0.556402s
matrix_RtAR: 1.13536s
matrix_trace: 0.00299916s
1.34324e+08
test_func: 1.14077s
t=3: n=1056
matrix_randomize: 0.000835138s
matrix_randomize: 0.000794751s
matrix_transpose: 0.00183551s
matrix_multiply: 0.32895s
matrix_multiply: 0.319001s
matrix_RtAR: 0.649942s
matrix_trace: 7.5252e-05s
1.47405e+08
test_func: 0.652244s
overall: 3.67216s
*/