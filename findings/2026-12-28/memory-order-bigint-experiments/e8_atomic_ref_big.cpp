#include <atomic>
#include <cstdint>
#include <iostream>

struct Big { uint64_t w[2]; };
struct Big4 { uint64_t w[4]; };

int main() {
    Big b{{1, 2}};
    std::atomic_ref<Big> r(b);
    std::cout << "atomic_ref<Big>.is_lock_free() = " << r.is_lock_free() << '\n'
              << "atomic_ref<Big>.is_always_lock_free = " << std::atomic_ref<Big>::is_always_lock_free << '\n';
    r.store(Big{{3, 4}}, std::memory_order_relaxed);
    auto v = r.load(std::memory_order_relaxed);
    std::cout << "stored/loaded lo=" << v.w[0] << " hi=" << v.w[1] << '\n';
    uint64_t x = 7;
    std::atomic_ref<uint64_t> r64(x);
    std::cout << "atomic_ref<uint64_t>.is_lock_free() = " << r64.is_lock_free() << '\n';
}
