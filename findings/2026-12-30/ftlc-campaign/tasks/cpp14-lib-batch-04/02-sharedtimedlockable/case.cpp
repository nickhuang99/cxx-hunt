// 02 SharedTimedLockable (named requirement, C++14): SharedLockable + try_lock_for / try_lock_until /
// try_lock_shared_for / try_lock_shared_until
#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <thread>
#include <cstdio>
#include <type_traits>

template<class...> using void_t = void;
template<class T, class = void> struct is_shared_timed_lockable : std::false_type {};
template<class T>
struct is_shared_timed_lockable<T, void_t<decltype(std::declval<T&>().try_lock_for(std::chrono::seconds(1))),
    decltype(std::declval<T&>().try_lock_until(std::chrono::steady_clock::now())),
    decltype(std::declval<T&>().try_lock_shared_for(std::chrono::seconds(1))),
    decltype(std::declval<T&>().try_lock_shared_until(std::chrono::steady_clock::now()))>> : std::true_type {};

int main() {
    std::shared_timed_mutex m;
    bool a = m.try_lock_for(std::chrono::milliseconds(5));
    if (a) m.unlock();
    bool b = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(5));
    if (b) m.unlock();
    bool c = m.try_lock_shared_for(std::chrono::milliseconds(5));
    if (c) m.unlock_shared();
    bool d = m.try_lock_shared_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(5));
    if (d) m.unlock_shared();
    // negative-time timeout: must return false / immediate failure path without deadlock
    bool z = m.try_lock_for(std::chrono::milliseconds(-1));
    if (z) m.unlock();
    // shared lock held: another thread's try_lock_shared_for succeeds, try_lock_for fails
    bool held_ok = false, excl_fail = false;
    {
        std::shared_lock<std::shared_timed_mutex> lk(m);
        held_ok = m.try_lock_shared_for(std::chrono::milliseconds(5));
        if (held_ok) m.unlock_shared();
        std::thread t([&]{ excl_fail = !m.try_lock_for(std::chrono::milliseconds(5)); });
        t.join();
    }
    std::printf("a=%d b=%d c=%d d=%d z=%d held=%d excl_fail=%d stl=%d\n",
                int(a), int(b), int(c), int(d), int(z), int(held_ok), int(excl_fail),
                int(is_shared_timed_lockable<std::shared_timed_mutex>::value));
    return 0;
}
