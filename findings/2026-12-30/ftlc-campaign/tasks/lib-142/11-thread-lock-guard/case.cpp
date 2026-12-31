#include <mutex>
#include <cstdio>
std::mutex m;
int main() {
    { std::lock_guard<std::mutex> g(m); std::printf("locked\n"); }
    std::printf("unlocked_try=%d\n", (int)m.try_lock());
    m.unlock();
    return 0;
}
