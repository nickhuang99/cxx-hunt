#include <atomic>
#include <cstdint>
#include <iostream>
int main() {
    __int128 v = 5;
    std::atomic_ref<__int128> r(v);
    std::cout << "atomic_ref<__int128>.is_lock_free() = " << r.is_lock_free() << '\n'
              << "is_always_lock_free = " << std::atomic_ref<__int128>::is_always_lock_free << '\n';
    r.store((__int128)7, std::memory_order_relaxed);
    std::cout << "v = " << (long long)v << '\n';
}
