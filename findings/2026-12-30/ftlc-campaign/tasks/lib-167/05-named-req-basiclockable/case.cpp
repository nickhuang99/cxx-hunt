#include <mutex>
#include <cstdio>
struct BL {
    int state;
    BL() : state(0) {}
    void lock() { state = 1; }
    void unlock() { state = 0; }
};
int main() {
    BL b;
    { std::lock_guard<BL> g(b); std::printf("locked=%d\n", b.state); }
    std::printf("after=%d\n", b.state);
    return 0;
}
