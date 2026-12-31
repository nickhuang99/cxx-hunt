#include <memory>
#include <cstdio>
int main() {
    void* p = new int(2);
    std::declare_reachable(p);
    void* q = std::undeclare_reachable(p);
    std::printf("same=%d\n", (int)(q == p));
    delete (int*)p;
    return 0;
}
