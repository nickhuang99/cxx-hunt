// neg: integral comparison functions mandate integer types (bool/double must be rejected)
#include <utility>
int main() { bool b = std::cmp_equal(1.5, 1); (void)b; return 0; }
