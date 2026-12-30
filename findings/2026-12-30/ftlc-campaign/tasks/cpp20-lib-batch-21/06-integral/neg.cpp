// neg: double is not std::integral.
#include <concepts>
template <std::integral T> T twice(T x) { return static_cast<T>(x + x); }
int main() { return (int)twice(1.5); }
