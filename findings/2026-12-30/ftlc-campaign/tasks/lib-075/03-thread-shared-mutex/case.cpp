#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;
    m.lock();
    int v = 1;
    m.unlock();
    std::printf("v=%d\n", v);
    return 0;
}
