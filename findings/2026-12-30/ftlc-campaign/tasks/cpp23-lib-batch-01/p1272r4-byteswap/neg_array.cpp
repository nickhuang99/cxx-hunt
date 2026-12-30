// P1272R4 boundary probe: byteswap requires trivially copyable integer (std::array is not an integer)
#include <bit>
#include <array>
int main() { std::array<unsigned char,2> a{1,2}; auto b = std::byteswap(a); return (int)b[0]; }
