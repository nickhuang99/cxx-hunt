// Minimal repro: std::assume_aligned<N> with N not a power of two — Mandates [ptr.align]/5.
// -std=c++20 -O0
#include <memory>
int main() {
    alignas(16) int x = 1;
    int* p = std::assume_aligned<3>(&x);
    return p == &x ? 0 : 1;
}
