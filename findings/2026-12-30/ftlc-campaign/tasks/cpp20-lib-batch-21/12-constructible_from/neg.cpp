// neg: S is not default-constructible, so constructible_from<S> is false.
#include <concepts>
struct S { S(int) {} };
template <class T> requires std::constructible_from<T> int mk() { return 1; }
int main() { return mk<S>(); }
