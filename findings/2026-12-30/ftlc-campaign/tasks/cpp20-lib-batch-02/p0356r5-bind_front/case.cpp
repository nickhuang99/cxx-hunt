#include <functional>
#include <string>
#include <iostream>

struct Obj {
    int base = 100;
    int add(int x, int y) const { return base + x + y; }
    int get() const { return base; }
};

int sum3(int a, int b, int c) { return a * 100 + b * 10 + c; }

int main() {
    auto f1 = std::bind_front(sum3, 1);
    auto f2 = std::bind_front(sum3, 1, 2);
    std::cout << f1(2, 3) << " " << f2(3) << " ";

    Obj o;
    auto m = std::bind_front(&Obj::add, &o, 5);
    std::cout << m(7) << " " << std::bind_front(&Obj::get, o)() << " ";

    // bound arguments are forwarded at call time: references stay references
    int n = 0;
    auto inc = std::bind_front([](int& x, int by) { x += by; return x; }, std::ref(n));
    std::cout << inc(3) << " " << n << " ";

    // lambda bound
    auto named = std::bind_front([](const std::string& s, int k) { return s.size() + k; }, std::string("abcd"));
    std::cout << named(1) << "\n";
    return 0;
}
