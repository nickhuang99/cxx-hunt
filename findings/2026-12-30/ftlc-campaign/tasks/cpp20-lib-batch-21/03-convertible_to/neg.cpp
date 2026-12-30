// neg: Base* -> Der* is not convertible (no implicit downcast).
#include <concepts>
struct Base {};
struct Der : Base {};
template <std::convertible_to<Der*> T> int f(T) { return 1; }
int main() { Base* b = nullptr; return f(b); }
