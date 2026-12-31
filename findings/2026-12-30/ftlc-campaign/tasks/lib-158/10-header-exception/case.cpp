#include <exception>
#include <cstdio>
int main() {
    try { throw std::runtime_error("x"); } catch (const std::exception& e) { printf("%d\n", (int)(e.what() != 0)); }
    printf("%d\n", (int)std::uncaught_exception());
    return 0;
}
