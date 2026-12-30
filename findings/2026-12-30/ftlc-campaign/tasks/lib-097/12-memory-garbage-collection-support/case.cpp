#include <memory>
#include <cstdio>
int main() {
    int* p = new int(1);
    std::declare_reachable(p);
    void* q = std::undeclare_reachable(p);
    std::printf("roundtrip=%d\n", (int)(q == p));
    delete p;
    return 0;
}
