// 小彭老师作业05：假装是多线程 HTTP 服务器 - 富连网大厂面试官觉得很赞
#include <functional>
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <string>
#include <thread>

int main() {
    
    auto t = std::chrono::steady_clock::now();
    auto t1 = t + std::chrono::seconds(30);
    auto dt = t1-t;
    int64_t sec = std::chrono::duration_cast<std::chrono::seconds>(dt).count();

    return 0;
}
