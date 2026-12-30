// neg: partial_ordering must NOT convert to weak_ordering
#include <compare>
int main() { std::weak_ordering w = std::partial_ordering::less; (void)w; return 0; }
