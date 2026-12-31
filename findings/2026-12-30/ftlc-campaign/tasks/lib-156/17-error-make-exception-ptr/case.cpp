#include <exception>
#include <cstdio>
int main() {
    std::exception_ptr p = std::make_exception_ptr(123);
    int got = 0;
    try { std::rethrow_exception(p); } catch (int x) { got = x; }
    printf("p=%d got=%d\n", (int)(p != std::exception_ptr()), got);
    return 0;
}
