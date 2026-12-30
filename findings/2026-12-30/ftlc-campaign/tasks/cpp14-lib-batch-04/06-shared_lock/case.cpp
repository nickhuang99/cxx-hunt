// 06 std::shared_lock (N3659 C++14): movable shared-ownership lock wrapper
#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <thread>
#include <cstdio>
#include <utility>

int main() {
    std::shared_timed_mutex m;
    int v = 0;
    std::shared_lock<std::shared_timed_mutex> lk(m);           // locked on construction
    bool b1 = lk.owns_lock();
    {
        std::shared_lock<std::shared_timed_mutex> lk2(std::move(lk));   // move ctor: ownership transfers
        b1 = b1 && !lk.owns_lock() && lk2.owns_lock();
        v += 1;
    }
    // deferred + try_lock
    std::shared_lock<std::shared_timed_mutex> d(m, std::defer_lock);
    bool b2 = !d.owns_lock() && d.try_lock() && d.owns_lock();
    d.unlock();
    // adopt_lock
    m.lock_shared();
    std::shared_lock<std::shared_timed_mutex> a(m, std::adopt_lock);
    bool b3 = a.owns_lock();
    a.unlock();
    // swap / mutex() / release
    std::shared_lock<std::shared_timed_mutex> x(m), y;
    x.swap(y);
    bool b4 = !x.owns_lock() && y.owns_lock() && (y.mutex() == &m);
    std::shared_timed_mutex* p = y.release();
    bool b5 = (p == &m) && !y.owns_lock();
    if (p) p->unlock_shared();
    // timed constructor
    std::shared_lock<std::shared_timed_mutex> tl(m, std::chrono::milliseconds(5));
    bool b6 = tl.owns_lock() && bool(tl);
    tl.unlock();
    // moved-from unique_lock-like: shared_lock on plain mutex? shared_lock<mutex> uses lock_shared() -> invalid
    std::printf("v=%d b=%d%d%d%d%d%d\n", v, int(b1), int(b2), int(b3), int(b4), int(b5), int(b6));
    return 0;
}
