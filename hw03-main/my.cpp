#include <iostream>
#include <vector>
#include <variant>
// #include <algorithm>

// 请修复这个函数的定义：10 分
template <class T>
std::ostream &operator<<(std::ostream &os, std::vector<T> const &a) {
    os << "{";
    for (size_t i = 0; i < a.size(); i++) {
        os << a[i];
        if (i != a.size() - 1)
            os << ", ";
    }
    os << "}";
    return os;
}

// 请修复这个函数的定义：10 分
template <class T1, class T2>
auto operator+(std::vector<T1> const &a, std::vector<T2> const &b) {
    // 请实现列表的逐元素加法！10 分
    // 例如 {1, 2} + {3, 4} = {4, 6}
    int len = std::min(a.size(), b.size());

    using CommonType = typename std::common_type<T1, T2>::type;
    std::vector<CommonType> ans(len);

    for (int i = 0; i < len; i ++) {
        ans[i] = a[i] + b[i];
    }

    return ans;
}


template <class T1, class T2>
std::variant<T1, T2> operator+(std::variant<T1, T2> const &a, std::variant<T1, T2> const &b) {
    // 请实现自动匹配容器中具体类型的加法！10 分
    std::variant<T1, T2> v;

    int flag_a = 0, flag_b = 0;

    std::visit([&](auto && arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, T1>) {
            flag_a = 1;
        } 
        else if constexpr (std::is_same_v<T, T2>) {
            flag_a = 2;
        } 
    }, a);

    std::visit([&](auto && arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, T1>) {
            flag_b = 1;
        } 
        else if constexpr (std::is_same_v<T, T2>) {
            flag_b = 2;
        } 
    }, b);

    // std::cout << flag_a << ' ' << flag_b << std::endl;
    if (flag_a == 1) {
        T1 ans = std::get<T1>(a);
        if (flag_b == 1) {
            T1 res = std::get<T1>(b);
            v = ans + res;
        }
        else {
            T2 res = std::get<T2>(b);
            v = ans + res;
        }
    }
    else {
        T2 ans = std::get<T2>(a);
        if (flag_b == 1) {
            T1 res = std::get<T1>(b);
            v = ans + res;
        }
        else {
            T2 res = std::get<T2>(b);
            v = ans + res;
        }
    }
    return v;
}

template <class T1, class T2, class T3>
std::variant<T1, T2> operator+(std::variant<T1, T2> const &a, std::vector<T3> const &b) {
    // 请实现自动匹配容器中具体类型的加法！10 分
    std::variant<T1, T2> v;

    int flag_a = 0;

    std::visit([&](auto && arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, T1>) {
            flag_a = 1;
        } 
        else if constexpr (std::is_same_v<T, T2>) {
            flag_a = 2;
        } 
    }, a);

    
    if (flag_a == 1) {
        T1 ans = std::get<T1>(a);
        v = ans + b;
    }
    else {
        T2 ans = std::get<T2>(a);
        v = ans + b;
    }
    return v;
}

template <class T1, class T2>
std::ostream &operator<<(std::ostream &os, std::variant<T1, T2> const &a) {
    // 请实现自动匹配容器中具体类型的打印！10 分
    std::visit([&](auto && arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, T1>) {
            os << std::get<T1>(a);
        } 
        else if constexpr (std::is_same_v<T, T2>) {
            os << std::get<T2>(a);
        } 
    }, a);
    return os;
}

int main() {
    std::vector<int> a = {1, 4, 2, 8, 5, 7};
    std::cout << a << std::endl;
    std::vector<double> b = {3.14, 2.718, 0.618};
    std::cout << b << std::endl;
    auto c = a + b;

    // 应该输出 1
    std::cout << (std::is_same_v<decltype(c), std::vector<double>>) << std::endl;

    // 应该输出 {4.14, 6.718, 2.618}
    std::cout << c << std::endl;

    std::variant<std::vector<int>, std::vector<double>> d = c;
    std::variant<std::vector<int>, std::vector<double>> e = a;
    d = d + c + e;

    std::visit([&](auto && arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::vector<int>>) {
            auto x = std::get<std::vector<int>>(d);
            std::cout << x << std::endl;
        } 
        else if constexpr (std::is_same_v<T, std::vector<double>>) {
            auto x = std::get<std::vector<double>>(d);
            std::cout << x << std::endl;
        } 
    }, d);
    // 应该输出 {9.28, 17.436, 7.236}
    std::cout << d << std::endl;

    return 0;
}
