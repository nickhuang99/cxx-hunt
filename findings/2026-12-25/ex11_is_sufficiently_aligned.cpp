#include <iostream>
#include <memory>

int main()
{
    alignas(16) int x = 0;
    std::cout << std::boolalpha
              << std::is_sufficiently_aligned<4>(&x) << '\n'
              << std::is_sufficiently_aligned<16>(&x) << '\n';
}
