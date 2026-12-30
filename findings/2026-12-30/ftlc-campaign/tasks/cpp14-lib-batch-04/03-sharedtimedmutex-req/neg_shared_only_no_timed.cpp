// negative probe: a SharedMutex-only type lacks try_lock_shared_until (SharedTimedMutex adds timed ops)
#include <shared_mutex>
#include <chrono>
struct SharedOnly {
    std::shared_timed_mutex m;
    void lock() { m.lock(); } bool try_lock() { return m.try_lock(); } void unlock() { m.unlock(); }
    void lock_shared() { m.lock_shared(); } bool try_lock_shared() { return m.try_lock_shared(); }
    void unlock_shared() { m.unlock_shared(); }
};
int main() { SharedOnly s; (void)s.try_lock_shared_until(std::chrono::steady_clock::now()); return 0; }
