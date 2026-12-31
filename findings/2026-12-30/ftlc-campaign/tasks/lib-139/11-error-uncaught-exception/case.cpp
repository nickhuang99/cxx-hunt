#include <exception>
#include <cstdio>
struct G { int before; G() : before(std::uncaught_exceptions()) {} ~G() { std::printf("in_dtor=%d\n", (int)std::uncaught_exceptions() > before); } };
int main() {
    std::printf("start=%d\n", std::uncaught_exceptions());
    try { G g; throw 1; } catch (...) {}
    std::printf("end=%d\n", std::uncaught_exceptions());
    return 0;
}
