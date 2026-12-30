// neg: int is not std::unsigned_integral.
#include <concepts>
template <std::unsigned_integral T> T bump(T x) { return static_cast<T>(x + 1); }
int main() { return (int)bump(-1); }
