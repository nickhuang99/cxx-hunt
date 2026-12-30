// 18 TimedLockable (named requirement, C++14): lock, try_lock, unlock, try_lock_for, try_lock_until
#include <mutex>
#include <shared_mutex>
#include <chrono>
#include <cstdio>
#include <type_traits>

struct TL {
    std::timed_mutex m;
    void lock() { m.lock(); }
    bool try_lock() { return m.try_lock(); }
    void unlock() { m.unlock(); }
    template<class R, class P> bool try_lock_for(const std::chrono::duration<R, P>& d) { return m.try_lock_for(d); }
    template<class C, class D> bool try_lock_until(const std::chrono::time_point<C, D>& t) { return m.try_lock_until(t); }
};

template<class...> using void_t = void;
template<class T, class = void> struct is_timed_lockable : std::false_type {};
template<class T>
struct is_timed_lockable<T, void_t<decltype(std::declval<T&>().lock()), decltype(std::declval<T&>().try_lock()),
    decltype(std::declval<T&>().unlock()), decltype(std::declval<T&>().try_lock_for(std::chrono::seconds(1))),
    decltype(std::declval<T&>().try_lock_until(std::chrono::steady_clock::now()))>> : std::true_type {};

int main() {
    TL t;
    std::unique_lock<TL> lk(t, std::defer_lock);
    bool a = lk.try_lock_for(std::chrono::milliseconds(5));
    if (a) lk.unlock();
    bool b = lk.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(5));
    if (b) lk.unlock();
    std::timed_mutex tm;
    bool c = tm.try_lock_for(std::chrono::milliseconds(5));
    if (c) tm.unlock();
    bool d = tm.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(5));
    if (d) tm.unlock();
    std::printf("a=%d b=%d c=%d d=%d tl=%d tm=%d\n", int(a), int(b), int(c), int(d),
                int(is_timed_lockable<TL>::value), int(is_timed_lockable<std::timed_mutex>::value));
    return 0;
}
