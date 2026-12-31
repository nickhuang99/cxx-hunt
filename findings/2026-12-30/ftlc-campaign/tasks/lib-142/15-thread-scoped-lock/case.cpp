#include <mutex>
#include <cstdio>
std::mutex m1, m2;
int main() {
    { std::scoped_lock l(m1, m2); std::printf("both\n"); }
    std::printf("rel1=%d rel2=%d\n", (int)m1.try_lock(), (int)m2.try_lock());
    m1.unlock(); m2.unlock();
    return 0;
}
