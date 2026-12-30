// neg: weak_ordering must NOT convert to strong_ordering
#include <compare>
int main() { std::strong_ordering s = std::weak_ordering::less; (void)s; return 0; }
