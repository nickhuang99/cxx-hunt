// 17 SharedMutex (named requirement, C++17; C++14 precursor SharedTimedMutex): lock + shared lock operations
#include <shared_mutex>
#include <mutex>
#include <cstdio>
#include <type_traits>

// minimal type implementing SharedMutex on top of shared_timed_mutex
struct SM {
    std::shared_timed_mutex m;
    void lock() { m.lock(); }
    bool try_lock() { return m.try_lock(); }
    void unlock() { m.unlock(); }
    void lock_shared() { m.lock_shared(); }
    bool try_lock_shared() { return m.try_lock_shared(); }
    void unlock_shared() { m.unlock_shared(); }
};

template<class...> using void_t = void;
template<class T, class = void> struct is_shared_mutex_req : std::false_type {};
template<class T>
struct is_shared_mutex_req<T, void_t<decltype(std::declval<T&>().lock()), decltype(std::declval<T&>().try_lock()),
    decltype(std::declval<T&>().unlock()), decltype(std::declval<T&>().lock_shared()),
    decltype(std::declval<T&>().try_lock_shared()), decltype(std::declval<T&>().unlock_shared())>>
    : std::true_type {};

int main() {
    SM m;
    std::unique_lock<SM> w(m);
    bool wl = w.owns_lock();
    w.unlock();
    std::shared_lock<SM> r(m);
    bool rl = r.owns_lock();
    r.unlock();
    bool t1 = m.try_lock(); if (t1) m.unlock();
    bool t2 = m.try_lock_shared(); if (t2) m.unlock_shared();
    std::printf("wl=%d rl=%d t=%d%d req_sm=%d req_stm=%d\n", int(wl), int(rl), int(t1), int(t2),
                int(is_shared_mutex_req<SM>::value),
                int(is_shared_mutex_req<std::shared_timed_mutex>::value));
    return 0;
}
