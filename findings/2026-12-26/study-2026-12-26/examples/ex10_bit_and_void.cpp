#include <bitset>
#include <functional>
#include <iostream>

int main()
{
    std::bit_and<void> and_;
    std::cout << "a     = " << std::bitset<8>(0b1100) << '\n'
              << "b     = " << std::bitset<8>(0b1010) << '\n'
              << "a & b = " << std::bitset<8>(and_(0b1100, 0b1010)) << '\n'
              << "c     = " << std::bitset<8>(0b1111) << '\n'
              << "d     = " << std::bitset<8>(0b0101) << '\n'
              << "c & d = " << std::bitset<8>(and_(0b1111, 0b0101)) << '\n';
}
