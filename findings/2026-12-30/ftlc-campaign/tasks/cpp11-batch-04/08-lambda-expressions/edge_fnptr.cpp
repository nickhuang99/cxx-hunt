// 08-lambda-expressions — EDGE: capture-less lambda -> function pointer;
// capturing lambda is NOT convertible to a function pointer; explicit return
// type mismatch is rejected; lambda in default argument is illegal (C++11).
#include <cstdio>
typedef int (*Fn)(int);
int call(Fn f, int x) { return f(x); }
int main() {
    auto l1 = [](int x) { return x + 1; };
    int c = 3;
    auto l2 = [c](int x) { return x + c; };
    std::printf("call %d l2 %d\n", call(l1, 9), l2(9));
    return 0;
}
