// 01 SharedLockable (named requirement, C++14): lock, try_lock, unlock, lock_shared, try_lock_shared, unlock_shared
#include <shared_mutex>
#include <mutex>
#include <thread>
#include <cstdio>

// minimal type satisfying SharedLockable (delegates to shared_timed_mutex)
struct MyShared {
    std::shared_timed_mutex m;
    void lock() { m.lock(); }
    bool try_lock() { return m.try_lock(); }
    void unlock() { m.unlock(); }
    void lock_shared() { m.lock_shared(); }
    bool try_lock_shared() { return m.try_lock_shared(); }
    void unlock_shared() { m.unlock_shared(); }
};

// compile-time probe that SharedLockable operations exist with expected return types
template<class...> using void_t = void;
template<class T, class = void> struct is_shared_lockable : std::false_type {};
template<class T>
struct is_shared_lockable<T, void_t<decltype(std::declval<T&>().lock()),
    decltype(std::declval<T&>().try_lock()), decltype(std::declval<T&>().unlock()),
    decltype(std::declval<T&>().lock_shared()), decltype(std::declval<T&>().try_lock_shared()),
    decltype(std::declval<T&>().unlock_shared())>> : std::true_type {};

int main() {
    MyShared m;
    int acc = 0;
    {
        std::shared_lock<MyShared> s1(m);          // shared lock
        std::shared_lock<MyShared> s2(m);          // second shared lock (shared owners allowed)
        acc += 1;
        std::thread t([&]{ std::shared_lock<MyShared> s3(m); acc += 1; });
        t.join();
    }
    {
        std::unique_lock<MyShared> u(m);           // exclusive lock after shared released
        acc += 10;
    }
    // try_lock_shared through shared_lock with try_to_lock
    std::shared_lock<MyShared> st(m, std::try_to_lock);
    bool got = st.owns_lock();
    if (got) st.unlock();
    // std::lock on two shared-lockable objects (Lockable requirement)
    MyShared a, b;
    std::unique_lock<MyShared> la(a, std::defer_lock), lb(b, std::defer_lock);
    std::lock(la, lb);
    bool both = la.owns_lock() && lb.owns_lock();
    std::printf("acc=%d got=%d both=%d has=%d\n", acc, int(got), int(both), int(is_shared_lockable<MyShared>::value));
    return 0;
}
