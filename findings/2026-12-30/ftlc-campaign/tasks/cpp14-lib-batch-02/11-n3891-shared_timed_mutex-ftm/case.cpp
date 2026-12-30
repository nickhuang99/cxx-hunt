#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <cstdio>

// N3891: revised wording for shared_timed_mutex (LWG issues on the wording; no API change,
// adds the feature-test macro __cpp_lib_shared_timed_mutex).
int main() {
    std::shared_timed_mutex m;
    bool ok1 = m.try_lock();
    if (ok1) m.unlock();
    bool ok2 = m.try_lock_shared();
    if (ok2) m.unlock_shared();
    bool ok3 = m.try_lock_for(std::chrono::milliseconds(5));
    if (ok3) m.unlock();
    bool ok4 = m.try_lock_shared_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(5));
    if (ok4) m.unlock_shared();
    std::printf("ok=%d%d%d%d\n", int(ok1), int(ok2), int(ok3), int(ok4));
#ifdef __cpp_lib_shared_timed_mutex
    std::printf("ftm=%ldL\n", (long)__cpp_lib_shared_timed_mutex);
#else
    std::printf("ftm=absent\n");
#endif
    return 0;
}
