// 10-noexcept — NEGATIVE: calling a noexcept(true) function that throws
// terminates ([except.ctor]/... [except.spec]/9: std::terminate is called).
// Also: a function pointer conversion from potentially-throwing to noexcept
// function pointer is ill-formed in C++17, but in C++11 the noexcept spec is
// not part of the function type; test the throwing-through-noexcept runtime rule.
#include <cstdio>
void bad() noexcept { throw 1; }
int main() {
    std::printf("before\n");
    bad();
    std::printf("after\n");
    return 0;
}
