#include <atomic>
#include <bitset>
#include <iostream>

int main()
{
    std::atomic<unsigned> x{0x0C};   // 0b0000_1100
    const unsigned mask = 0x0A;      // 0b0000_1010

    std::cout << "before: " << std::bitset<8>(x.load()) << '\n';
    std::cout << "xor   : " << std::bitset<8>(mask)   << '\n';

    const unsigned prev = std::atomic_fetch_xor(&x, mask);

    std::cout << "after : " << std::bitset<8>(x.load()) << '\n';
    std::cout << "prev  : " << std::bitset<8>(prev)   << '\n';
}
