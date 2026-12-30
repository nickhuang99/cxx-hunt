#include <cstdio>
// P1286R2 DR11: explicitly defaulted function whose exception spec differs from the implicit one
struct Pair { int a; int b; };
// C++20 DR11: a defaulted function that is not a special member? use explicit default dtor with same spec OK
struct E {
    ~E() noexcept(true) = default;
};
// defaulted copy-assignment whose implicit spec matches: OK
struct F {
    int v;
    F& operator=(const F&) noexcept = default;
};
int main() {
    E e; F f1{1}, f2{1}; f2 = f1;
    std::printf("E_ok=%d F=%d\n", 1, f2.v);
    (void)e;
    return 0;
}
