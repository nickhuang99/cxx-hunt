#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <thread>
#include <cstdio>

int main() {
    std::shared_timed_mutex m;
    int counter = 0;

    // shared (reader) lock via shared_lock
    {
        std::shared_lock<std::shared_timed_mutex> lk(m);
        counter += 1;
        int v = counter;
        // a second shared lock from a thread while we hold the shared lock succeeds
        std::thread t([&] { std::shared_lock<std::shared_timed_mutex> lk2(m); v += 100; });
        t.join();
        counter = v;
    }
    // exclusive lock
    {
        std::unique_lock<std::shared_timed_mutex> lk(m);
        counter += 10;
    }
    // deferred shared_lock + try_lock / unlock
    std::shared_lock<std::shared_timed_mutex> s(m, std::defer_lock);
    bool s1 = s.try_lock();
    if (s1) s.unlock();
    // timed reader / writer acquisitions
    bool rs = m.try_lock_shared_for(std::chrono::milliseconds(10));
    if (rs) m.unlock_shared();
    bool ws = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(10));
    if (ws) m.unlock();
    bool ts = false;
    {
        std::shared_lock<std::shared_timed_mutex> lk(m, std::chrono::milliseconds(10));
        ts = lk.owns_lock();
    }
    std::printf("counter=%d s1=%d rs=%d ws=%d ts=%d\n",
                counter, int(s1), int(rs), int(ws), int(ts));
    return 0;
}
