#include <mutex>
#include <cstdio>
int main() {
    std::mutex m;
    bool t1 = m.try_lock();
    bool t2 = m.try_lock();
    if (t1) m.unlock();
    std::unique_lock<std::mutex> lk(m);
    std::printf("t1=%d t2=%d owns=%d\n", (int)t1, (int)t2, (int)lk.owns_lock());
    return 0;
}
