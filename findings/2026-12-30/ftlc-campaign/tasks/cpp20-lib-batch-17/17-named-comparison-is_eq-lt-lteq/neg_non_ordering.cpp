// neg: is_eq on a non-comparison-category type (int) is ill-formed
#include <compare>
int main() { bool b = std::is_eq(1); (void)b; return 0; }
