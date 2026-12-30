// neg: partial_ordering::unordered has no strong/weak counterpart; partial->strong invalid
#include <compare>
int main() { std::strong_ordering s = std::partial_ordering::unordered; (void)s; return 0; }
