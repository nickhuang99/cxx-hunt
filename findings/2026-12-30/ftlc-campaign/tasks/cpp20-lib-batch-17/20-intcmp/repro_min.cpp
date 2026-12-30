// repro_min: cmp_equal mandates integer types; bool/double must be rejected ([utility.intcmp])
#include <utility>
int main() { return std::cmp_equal(1.5, 1) ? 0 : 1; }
