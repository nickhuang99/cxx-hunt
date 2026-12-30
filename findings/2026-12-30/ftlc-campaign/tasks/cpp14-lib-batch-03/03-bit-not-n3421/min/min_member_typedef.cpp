// min repro: C++14 typed std::bit_not<int> must expose argument_type / result_type
// (cppreference Member types; unary_function typedefs, deprecated C++17 / removed C++20)
#include <functional>
using A = std::bit_not<int>::argument_type;
using R = std::bit_not<int>::result_type;
int main() { A x = 1; R y = 2; (void)x; (void)y; return 0; }
