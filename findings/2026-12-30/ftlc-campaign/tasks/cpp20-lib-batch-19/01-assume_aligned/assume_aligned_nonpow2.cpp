// 01-assume_aligned — negative probe: N is a power of two (ISO [ptr.align]/5 Mandates: N is a power of two.)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
int main() {
    alignas(16) int x = 1;
    int* p = std::assume_aligned<3>(&x);   // ill-formed: 3 is not a power of two
    std::printf("%d\n", p == &x);
}
