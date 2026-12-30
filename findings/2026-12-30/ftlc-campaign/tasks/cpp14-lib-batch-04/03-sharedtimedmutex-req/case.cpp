// 03 SharedTimedMutex (named requirement, C++14): alias of SharedTimedLockable + TimedLockable
#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <cstdio>
#include <type_traits>

template<class...> using void_t = void;
template<class T, class = void> struct is_shared_timed_mutex : std::false_type {};
template<class T>
struct is_shared_timed_mutex<T, void_t<decltype(std::declval<T&>().lock()), decltype(std::declval<T&>().unlock()),
    decltype(std::declval<T&>().try_lock()), decltype(std::declval<T&>().lock_shared()),
    decltype(std::declval<T&>().unlock_shared()), decltype(std::declval<T&>().try_lock_shared()),
    decltype(std::declval<T&>().try_lock_for(std::chrono::seconds(1))),
    decltype(std::declval<T&>().try_lock_until(std::chrono::steady_clock::now())),
    decltype(std::declval<T&>().try_lock_shared_for(std::chrono::seconds(1))),
    decltype(std::declval<T&>().try_lock_shared_until(std::chrono::steady_clock::now()))>> : std::true_type {};

int main() {
    std::shared_timed_mutex m;
    std::shared_timed_mutex* p = &m;
    bool r1 = std::is_same<decltype(p->try_lock_shared()), bool>::value;
    bool r2 = std::is_same<decltype(p->try_lock_for(std::chrono::seconds(1))), bool>::value;
    bool r3 = std::is_same<decltype(p->try_lock_shared_for(std::chrono::seconds(1))), bool>::value;
    m.lock();
    m.unlock();
    m.lock_shared();
    m.unlock_shared();
    bool t1 = m.try_lock();
    if (t1) m.unlock();
    bool t2 = m.try_lock_shared();
    if (t2) m.unlock_shared();
    std::printf("req=%d rets=%d%d%d t=%d%d\n", int(is_shared_timed_mutex<std::shared_timed_mutex>::value),
                int(r1), int(r2), int(r3), int(t1), int(t2));
    return 0;
}
