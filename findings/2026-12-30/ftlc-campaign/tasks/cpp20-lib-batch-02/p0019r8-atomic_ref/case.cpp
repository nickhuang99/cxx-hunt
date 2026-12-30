#include <atomic>
#include <cstdint>
#include <iostream>

int main() {
    alignas(8) int arr[3] = {10, 20, 30};
    std::atomic_ref<int> r0(arr[0]);
    std::atomic_ref<int> r2(arr[2]);
    int old = r0.fetch_add(5);
    int prev = r2.exchange(99);
    std::cout << "old=" << old << " arr0=" << arr[0] << " prev=" << prev << " arr2=" << arr[2]
              << " lockfree=" << r0.is_lock_free() << "\n";

    // atomic_ref on a member inside a struct, with a CAS loop
    struct Box { long v; } box{0};
    std::atomic_ref<long> rb(box.v);
    long want = 0;
    bool ok = rb.compare_exchange_weak(want, 42);
    std::cout << "box=" << box.v << " ok=" << ok << "\n";

    // required_alignment is aligned to this object
    std::cout << (reinterpret_cast<std::uintptr_t>(&arr[0]) % r0.required_alignment == 0) << "\n";
    return 0;
}
