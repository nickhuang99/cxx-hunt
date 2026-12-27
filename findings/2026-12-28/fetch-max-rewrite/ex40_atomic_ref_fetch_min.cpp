#include <atomic>
#include <iostream>

// fetch_min on the referenced object, the mirror of fetch_max.
// The counter-example it prevents is the same load-compare-store race as for
// max: with a plain  if (v < cur) cur = v;  a concurrent writer can overwrite
// the smaller value with a larger one (lost update).  fetch_min is one
// atomic RMW: either it installs a smaller value or leaves the object alone.

// NOTE: this example requires -std=c++26: atomic_ref::fetch_min/fetch_max are
// C++26 (g++ 16.2 under -std=c++20: no member named 'fetch_min').

int main()
{
    int value = 9;
    std::atomic_ref<int> ref(value);

    const int prev = ref.fetch_min(4);   // C++26: atomic min on the referenced object
    std::cout << "prev = " << prev << ", value = " << value << '\n';   // 9, 4
    const int prev2 = ref.fetch_max(7);
    std::cout << "prev = " << prev2 << ", value = " << value << '\n';  // 4, 7
    std::cout << "is_lock_free() = " << ref.is_lock_free() << '\n';   // 1: 4-byte int
}
