// neg: compare_weak_order_fallback requires operator== (for the equivalent case)
#include <compare>
struct OnlyLt { int v; bool operator<(const OnlyLt& o) const { return v < o.v; } };
int main() { auto r = std::compare_weak_order_fallback(OnlyLt{1}, OnlyLt{2}); (void)r; return 0; }
