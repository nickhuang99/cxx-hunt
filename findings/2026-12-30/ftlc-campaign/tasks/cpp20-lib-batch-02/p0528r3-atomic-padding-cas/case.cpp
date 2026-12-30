#include <atomic>
#include <cstddef>
#include <cstring>
#include <iostream>

struct Padded { char a; int b; };   // sizeof == 8, 3 padding bytes after a
static_assert(sizeof(Padded) == 8, "need padding");

int main() {
    // same logical value, different (zeroed vs 0xAB-filled) padding bytes
    Padded x{}; x.a = 7; x.b = 0x12345678;
    Padded y{}; y.a = 7; y.b = 0x12345678;
    unsigned char* py = reinterpret_cast<unsigned char*>(&y);
    for (std::size_t i = sizeof(char); i < offsetof(Padded, b); ++i) py[i] = 0xAB;

    std::atomic<Padded> at(x);
    Padded expect{};
    expect.a = 7; expect.b = 0x12345678;
    unsigned char* pe = reinterpret_cast<unsigned char*>(&expect);
    for (std::size_t i = sizeof(char); i < offsetof(Padded, b); ++i) pe[i] = 0xCD;

    // P0528R3: compare_exchange must ignore padding bits -> succeeds
    bool ok = at.compare_exchange_strong(expect, y);
    Padded got = at.load();
    std::cout << "cas=" << ok << " a=" << int(got.a) << " b=" << std::hex << got.b << std::dec
              << " lockfree=" << at.is_lock_free() << "\n";
    return 0;
}
