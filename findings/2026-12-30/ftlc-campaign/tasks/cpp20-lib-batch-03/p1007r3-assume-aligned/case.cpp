// P1007R3 — std::assume_aligned()
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <memory>
#include <new>

int main() {
    // over-aligned allocation (64-byte aligned)
    void* raw = ::operator new(64, std::align_val_t{64});
    std::memset(raw, 0, 64);
    int* p = static_cast<int*>(raw);
    int* a = std::assume_aligned<64>(p);
    int* b = std::assume_aligned<64>(p);  // single-argument form used twice

    // alignment is guaranteed for the returned pointer; identity preserved in value
    bool same = (a == p) && (b == p);
    bool aligned = (reinterpret_cast<std::uintptr_t>(a) % 64 == 0);
    // comparison is still constexpr-usable in some contexts: check value handling
    std::printf("same=%d aligned=%d\n", (int)same, (int)aligned);
    ::operator delete(raw, std::align_val_t{64});
    return 0;
}
