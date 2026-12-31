#include <shared_mutex>
#include <mutex>
#include <cstdio>
std::shared_mutex m;
int main() {
    { std::shared_lock<std::shared_mutex> l(m); std::printf("shared\n"); }
    { std::unique_lock<std::shared_mutex> l(m); std::printf("unique\n"); }
    std::printf("try=%d\n", (int)m.try_lock());
    m.unlock();
    return 0;
}
