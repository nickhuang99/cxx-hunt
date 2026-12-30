// 05 std::shared_timed_mutex (N3891 C++14): shared+exclusive mutex with timed acquisitions
#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <thread>
#include <cstdio>

int main() {
    std::shared_timed_mutex m;
    int counter = 0;
    {
        std::shared_lock<std::shared_timed_mutex> lk(m);
        std::thread t([&]{ std::shared_lock<std::shared_timed_mutex> lk2(m); counter += 100; });
        t.join();
        counter += 1;
    }
    {
        std::unique_lock<std::shared_timed_mutex> lk(m);
        counter += 10;
    }
    bool for_ok = m.try_lock_for(std::chrono::milliseconds(10));
    if (for_ok) m.unlock();
    bool until_ok = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(10));
    if (until_ok) m.unlock();
    bool sf_ok = m.try_lock_shared_for(std::chrono::milliseconds(10));
    if (sf_ok) m.unlock_shared();
    bool su_ok = m.try_lock_shared_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(10));
    if (su_ok) m.unlock_shared();
    bool t_ok = m.try_lock();
    if (t_ok) m.unlock();
    bool ts_ok = m.try_lock_shared();
    if (ts_ok) m.unlock_shared();
    std::printf("counter=%d f=%d u=%d sf=%d su=%d t=%d ts=%d\n", counter,
                int(for_ok), int(until_ok), int(sf_ok), int(su_ok), int(t_ok), int(ts_ok));
    return 0;
}
