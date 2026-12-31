#include <mutex>
#include <chrono>
#include <cstdio>
int main() {
    std::timed_mutex m;
    bool a = m.try_lock_for(std::chrono::milliseconds(1));
    bool b = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(1));
    if (b) m.unlock();
    if (a) m.unlock();
    std::printf("a=%d b=%d\n", (int)a, (int)b);
    return 0;
}
