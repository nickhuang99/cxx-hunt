#include <exception>
#include <cstdio>
int main() {
    std::exception_ptr p;
    try { throw 42; } catch (...) { p = std::current_exception(); }
    int v = 0;
    try { std::rethrow_exception(p); } catch (int x) { v = x; }
    printf("p=%d v=%d\n", (int)(p != std::exception_ptr()), v);
    return 0;
}
