// neg: unsigned int (and bool) are not std::signed_integral.
#include <concepts>
template <std::signed_integral T> T abs2(T x) { return x < 0 ? static_cast<T>(-x) : x; }
int main() { return (int)abs2(1u); }
