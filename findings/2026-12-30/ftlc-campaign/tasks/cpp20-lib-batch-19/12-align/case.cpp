// 12-align — std::align  (LWG 2377 / [ptr.align])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
#include <cstdint>
#include <cstddef>
int main() {
    alignas(16) char buf[64];
    void* p = buf + 1;
    std::size_t space = 63;
    void* r = std::align(16, 8, p, space);
    std::printf("ok=%d aligned=%d consumed=%d left=%d\n", (int)(r != nullptr), (int)((reinterpret_cast<std::uintptr_t>(r) % 16) == 0), (int)(static_cast<char*>(p) - buf), (int)space);
    void* p2 = buf; std::size_t sp2 = 4;
    void* r2 = std::align(16, 8, p2, sp2);
    std::printf("fail=%d untouched=%d sp=%d\n", (int)(r2 == nullptr), (int)(p2 == buf), (int)sp2);
    void* p3 = buf; std::size_t sp3 = 64;
    void* r3 = std::align(8, 1, p3, sp3);
    std::printf("exact=%d off=%d\n", (int)(r3 == buf), (int)(static_cast<char*>(p3) - buf));
}
