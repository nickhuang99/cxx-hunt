#include <atomic>
#include <cstdint>
#include <iostream>

struct Big {
    uint64_t lo, hi;
};

int main() {
    std::cout << std::boolalpha
              << "sizeof(uint64_t)=" << sizeof(uint64_t) << " alignof=" << alignof(uint64_t) << '\n'
              << "sizeof(Big)=" << sizeof(Big) << " alignof(Big)=" << alignof(Big) << '\n'
              << "sizeof(__int128)=" << sizeof(__int128) << " alignof=" << alignof(__int128) << '\n'
              << "atomic<uint64_t>::is_always_lock_free = " << std::atomic<uint64_t>::is_always_lock_free << '\n'
              << "atomic<Big>     ::is_always_lock_free = " << std::atomic<Big>::is_always_lock_free << '\n'
              << "atomic<__int128>::is_always_lock_free = " << std::atomic<__int128>::is_always_lock_free << '\n';
    std::atomic<Big> b{};
    std::cout << "atomic<Big>().is_lock_free()     = " << b.is_lock_free() << '\n';
    std::atomic<__int128> i{};
    std::cout << "atomic<__int128>().is_lock_free()= " << i.is_lock_free() << '\n';
    std::atomic<uint64_t> u{};
    std::cout << "atomic<uint64_t>().is_lock_free()= " << u.is_lock_free() << '\n';
}
