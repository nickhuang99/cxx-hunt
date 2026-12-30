// neg: only_int requires std::same_as<int, T>; double must NOT satisfy same_as<int, double>.
#include <concepts>
template <std::same_as<int> T> int only_int(T x) { return x + 1; }
int main() { return only_int(1.0); }
