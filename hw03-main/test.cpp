#include <iostream>
#include <type_traits>
#include <variant>
#include <vector>

int main() {

    // 定义一个std::variant对象，可以存储int、double和std::string类型的值
    std::variant<int, double, std::string> v;

    // 存储int类型的值
    v = 10;
    
    std::variant<int, double, std::string> v1;

    v1 = v;
    v = 20;
    std::cout << std::get<int>(v) << std::get<int>(v1) << std::endl;
    return 0;
}