#include <exception>
#include <cstdio>
struct G { bool* out; ~G() { *out = std::uncaught_exception(); } };
int main() {
    bool seen = false;
    try { G g; g.out = &seen; throw 1; } catch (...) { }
    printf("outside=%d during=%d\n", (int)std::uncaught_exception(), (int)seen);
    return 0;
}
