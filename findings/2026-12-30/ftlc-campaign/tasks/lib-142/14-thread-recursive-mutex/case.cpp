#include <mutex>
#include <cstdio>
std::recursive_mutex m;
void rec(int n) { m.lock(); if (n > 0) rec(n - 1); m.unlock(); }
int main() {
    rec(3);
    std::printf("ok=%d\n", (int)m.try_lock());
    m.unlock();
    return 0;
}
