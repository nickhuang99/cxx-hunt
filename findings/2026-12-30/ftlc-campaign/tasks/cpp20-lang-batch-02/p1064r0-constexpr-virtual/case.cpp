// P1064R0 constexpr virtual function (C++20)
// [why] Allows virtual functions to be declared constexpr and invoked in
// constant evaluation when the dynamic type is known (cppreference
// language/constexpr.html; FTM __cpp_constexpr 202002L).
#include <cstdio>

struct Base {
    constexpr virtual int f() const { return 1; }
    constexpr virtual ~Base() {}
};
struct Der : Base {
    constexpr int f() const override { return 2; }
};

constexpr int call(const Base& b) { return b.f(); }   // virtual dispatch in constexpr

int main() {
    constexpr Der d{};
    constexpr int x = call(d);
    constexpr int y = call(Base{});
    std::printf("%d %d ", x, y);
    Der d2{};
    Base* bp = &d2;
    std::printf("%d ", bp->f());
    std::printf("%d\n", (int)(x == 2 && y == 1));
    return 0;
}
