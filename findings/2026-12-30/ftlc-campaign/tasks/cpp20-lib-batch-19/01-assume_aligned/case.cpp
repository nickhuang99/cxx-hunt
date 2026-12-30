// 01-assume_aligned — std::assume_aligned  (P1007R3)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
#include <cstdint>
#include <type_traits>
int main() {
    alignas(64) int buf[8] = {0,1,2,3,4,5,6,7};
    int* p = std::assume_aligned<64>(buf);
    static_assert(noexcept(std::assume_aligned<64>(buf)));
    static_assert(std::is_same_v<decltype(std::assume_aligned<64>(buf)), int*>);
    std::printf("same=%d align64=%d val=%d\n", (int)(p == buf), (int)((reinterpret_cast<std::uintptr_t>(p) % 64) == 0), p[3]);
    const int* cp = std::assume_aligned<16>(static_cast<const int*>(buf));
    std::printf("const=%d cv=%d\n", (int)(cp == buf), (int)std::is_same_v<decltype(std::assume_aligned<16>(cp)), const int*>);
#ifdef __cpp_lib_assume_aligned
    std::printf("ftm=%ld\n", (long)__cpp_lib_assume_aligned);
#else
    std::printf("ftm=none\n");
#endif
}
