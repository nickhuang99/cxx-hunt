#include <functional>
#include <iostream>

int main()
{
    std::bit_and<void> and_;
    std::cout << and_(0b1100, 0b1010) << '\n'   // 8
              << and_(0b1111, 0b0101) << '\n';  // 5
}
