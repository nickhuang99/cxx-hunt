#include <memory>
#include <cstdio>
int main() {
    void* p = new int(1);
    std::declare_reachable(p);
    std::undeclare_reachable(p);
    std::printf("ok=%d\n", (int)(p != 0));
    delete (int*)p;
    return 0;
}
