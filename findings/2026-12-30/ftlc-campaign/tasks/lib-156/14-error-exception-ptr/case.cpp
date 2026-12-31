#include <exception>
#include <cstdio>
int main() {
    std::exception_ptr p;
    printf("null=%d bool=%d eq=%d\n", (int)(p == std::exception_ptr()), (int)(bool(p)), (int)(p == nullptr));
    try { throw 7; } catch (...) { p = std::current_exception(); }
    printf("set=%d bool=%d\n", (int)(p != std::exception_ptr()), (int)(bool(p)));
    return 0;
}
