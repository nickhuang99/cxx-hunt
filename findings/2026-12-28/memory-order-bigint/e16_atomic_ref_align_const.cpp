#include <atomic>
#include <cstdint>
#include <iostream>
#include <type_traits>

int main() {
    std::cout << std::boolalpha
              << "atomic_ref<int>::required_alignment     = " << std::atomic_ref<int>::required_alignment << '\n'
              << "alignof(int)                            = " << alignof(int) << '\n'
              << "atomic_ref<uint64_t>::required_alignment= " << std::atomic_ref<uint64_t>::required_alignment << '\n'
              << "alignof(uint64_t)                       = " << alignof(uint64_t) << '\n'
              << "atomic_ref<__int128>::required_alignment= " << std::atomic_ref<__int128>::required_alignment << '\n'
              << "alignof(__int128)                       = " << alignof(__int128) << '\n'
              << "is_const_v<decltype(*std::declval<std::atomic_ref<const int>>().ptr)>? (see below)\n";

    // atomic_ref<const T> is allowed (value_type = remove_cv_t<T>)
    const int c = 5;
    std::atomic_ref<const int> rc(c);
    std::cout << "atomic_ref<const int>.load()             = " << rc.load() << '\n'
              << "atomic_ref<const int>::is_always_lock_free = " << std::atomic_ref<const int>::is_always_lock_free << '\n';

    // misalignment: an int at offset 1 inside a byte buffer is NOT aligned to
    // required_alignment -> constructing atomic_ref is UB (no diagnostic).
    alignas(16) unsigned char buf[32] = {};
    int* p = new (buf + 1) int(7);          // offset 1 -> misaligned
    std::cout << "misaligned int address % 4 = " << (reinterpret_cast<uintptr_t>(p) % 4)
              << "   (required_alignment of atomic_ref<int> = "
              << std::atomic_ref<int>::required_alignment << ")\n";
    // the check you must do yourself (the library does not):
    std::cout << "aligned ok? " << (reinterpret_cast<uintptr_t>(p) %
                                     std::atomic_ref<int>::required_alignment == 0) << '\n';
}
