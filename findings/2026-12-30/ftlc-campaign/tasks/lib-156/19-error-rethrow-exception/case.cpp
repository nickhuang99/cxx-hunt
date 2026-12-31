#include <exception>
#include <cstdio>
int main() {
    std::exception_ptr p = std::make_exception_ptr(9);
    int v = 0;
    try { std::rethrow_exception(p); } catch (int x) { v = x; }
    printf("v=%d\n", v);
    return 0;
}
