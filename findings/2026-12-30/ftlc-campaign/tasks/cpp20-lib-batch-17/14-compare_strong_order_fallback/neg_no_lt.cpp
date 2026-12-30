// neg: compare_strong_order_fallback requires operator< and operator==
#include <compare>
struct Empty {};
int main() { auto r = std::compare_strong_order_fallback(Empty{}, Empty{}); (void)r; return 0; }
