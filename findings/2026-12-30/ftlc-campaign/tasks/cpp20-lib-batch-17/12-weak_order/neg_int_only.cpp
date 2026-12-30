// neg: weak_order on a type with only operator< is ill-formed
#include <compare>
struct L { int v; bool operator<(const L& o) const { return v < o.v; } };
int main() { auto r = std::weak_order(L{1}, L{2}); (void)r; return 0; }
