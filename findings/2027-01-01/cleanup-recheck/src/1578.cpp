#include <cmath>
#include <type_traits>
static_assert(std::is_same<decltype(std::beta(2.0f, 3.0f)), float>::value, "beta(float) must return float");
int main() {}
