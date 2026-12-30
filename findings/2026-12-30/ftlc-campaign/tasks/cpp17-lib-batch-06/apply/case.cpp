// std::apply (P0229R1) — C++17: 以 tuple-like 参数调用可调用体。
#include <tuple>
#include <utility>
#include <cstdio>
#include <string>
#include <array>
#include <functional>

int add3(int a, int b, int c) { return a + b + c; }
std::string join(const std::string& a, int b) { return a + ":" + std::to_string(b); }

struct Obj {
    int base;
    int sum(int x, int y) const { return base + x + y; }
};

int main() {
    std::printf("add=%d\n", std::apply(add3, std::tuple<int,int,int>(1,2,3)));
    std::printf("join=%s\n", std::apply(join, std::make_pair(std::string("k"), 5)).c_str());
    std::printf("array=%d\n", std::apply(add3, std::array<int,3>{4,5,6}));
    // 空 tuple -> 无参调用
    std::printf("empty=%d\n", std::apply([]() { return 99; }, std::tuple<>{}));
    // 成员函数指针 + 对象 + 参数
    Obj o{10};
    std::printf("member=%d\n", std::apply(&Obj::sum, std::tuple<Obj&, int, int>(o, 1, 2)));
    // 引用包装 + tie 修改
    int a = 1; std::string s = "x";
    std::apply([](int& r, std::string& rs) { r += 10; rs += "!"; },
               std::tie(a, s));
    std::printf("a=%d s=%s\n", a, s.c_str());
    // 转发非 const 引用 tuple
    std::tuple<int,int> t(7, 8);
    std::apply([](int& x, int& y) { x *= 2; y *= 2; }, t);
    std::printf("t=%d,%d\n", std::get<0>(t), std::get<1>(t));
    // 返回值 + 抛异常穿透
    try {
        std::apply([](int) { throw 42; }, std::make_tuple(1));
    } catch (int e) { std::printf("caught=%d\n", e); }
    return 0;
}
