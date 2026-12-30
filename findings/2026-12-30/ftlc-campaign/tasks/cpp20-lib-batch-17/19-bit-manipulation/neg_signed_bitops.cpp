// neg: bit_ceil/bit_width/rotl require unsigned integer types (signed int is rejected)
#include <bit>
#include <iostream>
int main() { std::cout << std::bit_width(-1) << "\n"; return 0; }
