#include <exception>
#include <cstdio>
int main() {
    std::exception_ptr ep;
    try { throw 42; } catch (...) { ep = std::current_exception(); }
    int v = 0;
    try { std::rethrow_exception(ep); } catch (int x) { v = x; }
    std::printf("v=%d has=%d\n", v, (int)(ep != nullptr));
    return 0;
}
