// cppreference / w/cpp/memory/assume_aligned — Example (draft)
// Requirement: C++20 <memory>
// Design purpose: tell the optimizer a pointer is over-aligned so it can emit aligned vector loads;
// the returned pointer is what must be used.
#include <memory>
#include <new>
#include <iostream>

int main()
{
    alignas(64) int data[16];
    for (int i = 0; i < 16; ++i) data[i] = i;
    int* p = std::assume_aligned<64>(data);
    std::cout << "same address: " << (p == data) << '\n';
    int sum = 0;
    for (int i = 0; i < 16; ++i) sum += p[i];
    std::cout << "sum = " << sum << '\n';
}
