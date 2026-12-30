// min repro: C++14 typed std::multiplies<int> must expose first_argument_type / second_argument_type / result_type
// (cppreference Member types; binary_function typedefs, deprecated C++17 / removed C++20)
#include <functional>
using A = std::multiplies<int>::first_argument_type;
using B = std::multiplies<int>::second_argument_type;
using R = std::multiplies<int>::result_type;
int main() { A x = 1; B y = 2; R z = 3; (void)x; (void)y; (void)z; return 0; }
