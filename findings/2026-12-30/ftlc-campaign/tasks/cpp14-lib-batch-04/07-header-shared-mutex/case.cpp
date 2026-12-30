// 07 <shared_mutex> header (C++14): provides SharedMutex types, shared_lock, shared_timed_mutex, lock_shared tags
#include <shared_mutex>
#include <mutex>
#include <cstdio>
#include <type_traits>

int main() {
    // the header must provide these names (C++14): shared_timed_mutex, shared_lock, plus C++17 shared_mutex/lock_guard/unique_lock
    std::shared_timed_mutex m;
    std::shared_lock<std::shared_timed_mutex> sl(m);
    bool b1 = sl.owns_lock();
    sl.unlock();
    // lock_shared/unlock_shared on the mutex object directly
    m.lock_shared();
    m.unlock_shared();
    // shared_lock is copy-assignable? no (move only); is_move_constructible yes
    bool mv = std::is_move_constructible<std::shared_lock<std::shared_timed_mutex>>::value;
    bool nc = std::is_copy_constructible<std::shared_lock<std::shared_timed_mutex>>::value;
    std::printf("b1=%d mv=%d copy=%d\n", int(b1), int(mv), int(nc));
    return 0;
}
