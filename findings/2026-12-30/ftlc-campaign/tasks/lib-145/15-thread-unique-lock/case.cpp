#include <mutex>
#include <cstdio>
int main() {
    std::mutex m;
    std::unique_lock<std::mutex> l(m);
    std::printf("owns=%d\n", (int)l.owns_lock());
    l.unlock();
    std::printf("after=%d\n", (int)l.owns_lock());
    l.lock();
    std::printf("relocked=%d\n", (int)l.owns_lock());
    return 0;
}
