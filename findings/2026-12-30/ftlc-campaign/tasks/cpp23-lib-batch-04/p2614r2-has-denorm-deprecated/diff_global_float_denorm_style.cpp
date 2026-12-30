#include <limits>
#include <cstdio>
// boundary: in C++23 the type is std::float_denorm_style only; unqualified ::float_denorm_style is not declared
int main(){ std::printf("%d\n", (int)float_denorm_style::denorm_present); }
