// P0883R2 constexpr default constructor of std::atomic and std::atomic_flag (value-initialization)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/atomic.html & atomic_flag/atomic_flag.html
// Why: atoms can be default-constructed in constexpr context and are value-initialized (T()) since C++20.
#include <atomic>
#include <cstdio>

constexpr std::atomic<int> ai{};         // constexpr default ctor since C++20 (value-initializes T)
constexpr std::atomic_flag af{};         // constexpr atomic_flag() noexcept since C++20 -> clear state
static_assert(true);                     // (load()/test() are NOT constexpr in C++20; see neg probes)

int main() {
    std::atomic<int> a{};                // value-initialized -> 0 (P0883R2; pre-C++20 uninitialized)
    std::atomic<long> l{};
    std::atomic<float> f{};
    printf("%d %ld %d\n", a.load(), l.load(), (int)f.load());
    std::atomic_flag fm;                 // default ctor (C++20: clear state)
    printf("flag_init=%d\n", (int)!fm.test_and_set());
    printf("lockfree=%d\n", (int)std::atomic<int>{}.is_lock_free());
    return 0;
}
