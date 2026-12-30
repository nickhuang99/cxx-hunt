// P0409R2: Allow lambda capture [=, this]   (ISO C++20 [expr.prim.lambda.capture])
#include <cstdio>
struct S {
    int x = 7;
    int member() {
        auto l = [=, this] { return this->x + x + 1; };   // C++20: explicit this + implicit by-copy
        auto m = [this] { return x * 2; };                // explicit this
        return l() + m();
    }
    int ptr() {
        auto p = [=, this] { return &this->x; };
        return *p();
    }
};
int main() {
    S s; s.x = 10;
    std::printf("member=%d ptr=%d\n", s.member(), s.ptr());
    auto l = [=] { return 1; };                          // plain [=] still ok
    std::printf("plain=%d\n", l());
    return 0;
}
