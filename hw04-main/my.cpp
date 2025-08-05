#include <cstdio>
#include <cstdlib>
#include <vector>
#include <chrono>
#include <cmath>

static float frand() {
    return (float)rand() / RAND_MAX * 2 - 1;
}


constexpr int N = 48;

struct Star {
    float px[N], py[N], pz[N];
    float vx[N], vy[N], vz[N];
    float mass[N];
};


Star stars;

const float F = frand();

void init() {

#pragma GCC unroll 4
    for (int i = 0; i < N; i ++) {
        stars.px[i] = F;
        stars.py[i] = F;
        stars.pz[i] = F;
        stars.vx[i] = F;
        stars.vy[i] = F;
        stars.vz[i] = F;
        stars.mass[i] = F + 1;
    }

}

constexpr float G = 0.001;
constexpr float eps = 0.001;
constexpr float dt = 0.01;

void step() {
    for (std::size_t i = 0; i < N; i ++) {

        float vx_tmp = 0;
        float vy_tmp = 0;
        float vz_tmp = 0;
        for (std::size_t j = 0; j < N; j ++) {
            float dx = stars.px[j] - stars.px[i];
            float dy = stars.py[j] - stars.py[i];
            float dz = stars.pz[j] - stars.pz[i];
            float d2 = dx * dx + dy * dy + dz * dz + eps * eps;
            d2 *= std::sqrt(d2);
            float d = 1 / d2;
            vx_tmp += dx * stars.mass[j] * G * dt * d;
            vy_tmp += dy * stars.mass[j] * G * dt * d;
            vz_tmp += dz * stars.mass[j] * G * dt * d;
        }
        stars.vx[i] += vx_tmp;
        stars.vy[i] += vy_tmp;
        stars.vz[i] += vz_tmp;
    }

#pragma GCC unroll 4
    for (std::size_t i = 0; i < N; i ++) {
        stars.px[i] += stars.vx[i] * dt;
        stars.py[i] += stars.vy[i] * dt;
        stars.pz[i] += stars.vz[i] * dt;
    }
}

float calc() {
    float energy = 0;
    for (std::size_t i = 0; i < N; i++) {
        float v2 = stars.vx[i] * stars.vx[i] + stars.vy[i] * stars.vy[i] + stars.vz[i] * stars.vz[i];
        energy += stars.mass[i] * v2 * 0.5;
        for (std::size_t j = 0; j < N; j++) {
            float dx = stars.px[j] - stars.px[i];
            float dy = stars.py[j] - stars.py[i];
            float dz = stars.pz[j] - stars.pz[i];
            float d2 = dx * dx + dy * dy + dz * dz + eps * eps;
            energy -= stars.mass[i] * stars.mass[j] * G / std::sqrt(d2) * 0.5;
        }
    }
    return energy;
}

template <class Func>
long benchmark(Func const &func) {
    auto t0 = std::chrono::steady_clock::now();
    func();
    auto t1 = std::chrono::steady_clock::now();
    auto dt = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0);
    return dt.count();
}

int main() {
    init();
    printf("Initial energy: %f\n", calc());
    auto dt = benchmark([&] {
        for (int i = 0; i < 100000; i++)
            step();
    });
    printf("Final energy: %f\n", calc());
    printf("Time elapsed: %ld ms\n", dt);
    return 0;
}
