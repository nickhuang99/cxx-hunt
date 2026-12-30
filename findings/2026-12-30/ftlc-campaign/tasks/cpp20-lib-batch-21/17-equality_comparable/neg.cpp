// neg: NoEq has no operator== -> not equality_comparable.
#include <concepts>
struct NoEq { int v; };
template <std::equality_comparable T> bool same(const T& a, const T& b) { return a == b; }
int main() { NoEq a{1}, b{2}; return same(a, b); }
