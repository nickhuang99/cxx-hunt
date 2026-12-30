#include <exception>
#include <cstdio>
struct G {
    int& flag;
    G(int& f) : flag(f) {}
    ~G() { flag = (int)std::uncaught_exception(); }
};
int main() {
    int during = 0, outside = 0;
    { G g(outside); }
    try { G g(during); throw 1; } catch (int) {}
    std::printf("during=%d outside=%d\n", during, outside);
    return 0;
}
