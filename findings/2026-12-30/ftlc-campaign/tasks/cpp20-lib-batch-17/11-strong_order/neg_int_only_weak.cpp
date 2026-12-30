// neg: strong_order on a type with only operator< is ill-formed (need fallback)
#include <compare>
struct L { int v; bool operator<(const L& o) const { return v < o.v; } };
int main() { auto r = std::strong_order(L{1}, L{2}); (void)r; return 0; }
