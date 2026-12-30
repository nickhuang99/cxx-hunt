// neg: partial_order requires <=> or weak-order/partial-order-category convertible; a type with only < fails
#include <compare>
struct L { int v; bool operator<(const L& o) const { return v < o.v; } };
int main() { auto r = std::partial_order(L{1}, L{2}); (void)r; return 0; }
