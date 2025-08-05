#include <iostream>
#include <cstdlib>
#include <vector>
#include <cmath>
#include <numeric>
#include <algorithm>
#include "pod.h"
#include "ticktock.h"
#include <tbb/parallel_for.h>
#include <tbb/parallel_reduce.h>
#include <tbb/parallel_scan.h>
#include <tbb/parallel_for_each.h>
#include <tbb/blocked_range.h>
#include <tbb/spin_mutex.h>
#include <tbb/concurrent_vector.h>
#include <tbb/task_arena.h>
#include <tbb/parallel_sort.h>

#define PARALLEL_SORT_NULL 0
#define PARALLEL_FOR_SORT  1
#define PARALLEL_SORT_SORT 2
#define	PARALLEL_TYPE_NULL 0
#define	PARALLEL_TYPE_FOR  1
#define	PARALLEL_TYPE_RANDOM_ALLOC 2
#define SPTT PARALLEL_TYPE_FOR

// TODO: 并行化所有这些 for 循环

template <class T, class Func>
std::vector<T> fill(std::vector<T> &arr, Func const &func) {
    TICK(fill);

#if (SPTT == PARALLEL_TYPE_RANDOM_ALLOC) //fill: 0.226755s fill: 0.238678s
    //创建任务域，建立4个线程
    size_t n = arr.size();
    tbb::task_arena ta(4);
    ta.execute([&] {
        tbb::parallel_for((size_t)0, (size_t)n, [&] (size_t i) {
            arr[i] = func(i);
        });
    });

#elif (SPTT == PARALLEL_TYPE_FOR) // fill: 0.0899193s fill: 0.0840325s
    //不创建任务域
    size_t n = arr.size();
    tbb::parallel_for((size_t)0, (size_t)n, [&] (size_t i) {
        arr[i] = func(i);
    });


#else
    for (size_t i = 0; i < arr.size(); i++) {
        arr[i] = func(i);
    }

#endif
    TOCK(fill);
    return arr;
}

template <class T>
void saxpy(T a, std::vector<T> &x, std::vector<T> const &y) {
    TICK(saxpy);

#if (SPTT == PARALLEL_TYPE_RANDOM_ALLOC) //fill: 0.226755s fill: 0.238678s
    //创建任务域，建立4个线程
    size_t n = x.size();
    tbb::task_arena ta(4);
    ta.execute([&] {
        tbb::parallel_for((size_t)0, (size_t)n, [&] (size_t i) {
            x[i] = a * x[i] + y[i];
        });
    });

#elif (SPTT == PARALLEL_TYPE_FOR) // saxpy: 0.0296087s
    //不创建任务域
    size_t n = x.size();
    tbb::parallel_for((size_t)0, (size_t)n, [&] (size_t i) {
        x[i] = a * x[i] + y[i];
    });

#else
    for (size_t i = 0; i < x.size(); i++) {
       x[i] = a * x[i] + y[i];
    }

#endif
    TOCK(saxpy);
}

template <class T>
T sqrtdot(std::vector<T> const &x, std::vector<T> const &y) {
    TICK(sqrtdot);

    size_t n = (size_t)std::min(x.size(), y.size());
    T res = tbb::parallel_reduce(tbb::blocked_range<size_t>(0, n), (T)(0), 
    [&] (tbb::blocked_range<size_t> r, T local_res) {
        for (size_t i = r.begin(); i < r.end(); i ++) {
            local_res += x[i] * y[i];
        }
        return local_res;
    }, [] (T a, T b) {
        return a + b;
    });

    // T ret = 0;
    // for (size_t i = 0; i < std::min(x.size(), y.size()); i++) {
    //     ret += x[i] * y[i];
    // }
    // ret = std::sqrt(ret);
    TOCK(sqrtdot);
    return res;
}

template <class T>
T minvalue(std::vector<T> const &x) {
    TICK(minvalue);
    size_t n = x.size();
    T ret = tbb::parallel_reduce(tbb::blocked_range<size_t>(0, n), x[1],
    [&] (tbb::blocked_range<size_t> r, T local_ret) {
        for (size_t i = r.begin(); i < r.end(); i++) {
            if (x[i] < local_ret)
                local_ret = x[i];
        }
        return local_ret;
    }, [] (T x, T y) {
        return std::min(x, y);
    });

    // T ret = x[0];
    // for (size_t i = 1; i < x.size(); i++) {
    //     if (x[i] < ret)
    //         ret = x[i];
    // }
    TOCK(minvalue);
    return ret;
}

template <class T>
auto magicfilter(std::vector<T> const &x, std::vector<T> const &y) {
    TICK(magicfilter);
    size_t n = (size_t)std::min(x.size(), y.size());
    std::vector<pod<T>> res;  // 避免初始化
    std::atomic<size_t> res_size = 0;
    res.resize(n);

    tbb::parallel_for(tbb::blocked_range<size_t>(0, n),
    [&] (tbb::blocked_range<size_t> r) {
        std::vector<pod<T>> local_res(r.size());
        size_t lrsize = 0;
        for (size_t i = r.begin(); i < r.end(); i++) {
            if (x[i] > y[i]) {
                local_res[lrsize++] = x[i];
            } 
            else if (y[i] > x[i] && y[i] > 0.5f) {
                local_res[lrsize++] = y[i];
                local_res[lrsize++] = x[i] + y[i];
            }
        }
        size_t base = res_size.fetch_add(lrsize);
        for (size_t i = 0; i < lrsize; i++) {
            res[base + i] = local_res[i];
        }
    });
    res.resize(res_size);

    // std::vector<T> res;
    // for (size_t i = 0; i < std::min(x.size(), y.size()); i++) {
    //     if (x[i] > y[i]) {
    //         res.push_back(x[i]);
    //     } else if (y[i] > x[i] && y[i] > 0.5f) {
    //         res.push_back(y[i]);
    //         res.push_back(x[i] * y[i]);
    //     }
    // }
    TOCK(magicfilter);
    return res;
}

template <class T>
T scanner(std::vector<T> &x) {
    TICK(scanner);
    size_t n = x.size();
    T ret = tbb::parallel_scan(tbb::blocked_range<size_t>(0, n), 0,
    [&] (tbb::blocked_range<size_t> r, T local_ret, auto is_final) {
        for (size_t i = r.begin(); i < r.end(); i++) {
            local_ret += x[i];
            if (is_final) {
                x[i] = local_ret;
            }
        }
        return local_ret;
    }, [] (T x, T y) {
        return x + y;
    });
    // T ret = 0;
    // for (size_t i = 0; i < x.size(); i++) {
    //     ret += x[i];
    //     x[i] = ret;
    // }
    TOCK(scanner);
    return ret;
}

int main() {
    size_t n = 1<<26;
    std::vector<float> x(n);
    std::vector<float> y(n);

    fill(x, [&] (size_t i) { return std::sin(i); });
    fill(y, [&] (size_t i) { return std::cos(i); });

    saxpy(0.5f, x, y);

    std::cout << sqrtdot(x, y) << std::endl;
    std::cout << minvalue(x) << std::endl;

    auto arr = magicfilter(x, y);
    std::cout << arr.size() << std::endl;

    scanner(x);
    std::cout << std::reduce(x.begin(), x.end()) << std::endl;

    return 0;
}

/*
fill: 0.0889069s
fill: 0.080662s
saxpy: 0.029169s
sqrtdot: 0.018224s
3.35544e+07
minvalue: 0.0103249s
-1.11803
magicfilter: 0.164603s
55924034
scanner: 0.0307581s
1.1484e+08
*/
