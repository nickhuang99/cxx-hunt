// neg: int is not std::floating_point.
#include <concepts>
template <std::floating_point T> T half(T x) { return x / T(2); }
int main() { return (int)half(5); }
