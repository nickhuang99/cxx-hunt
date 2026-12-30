#include <numeric>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::midpoint(1, 2.0)), double>); // gcc/clang reject: no mixed midpoint
int main(){}
