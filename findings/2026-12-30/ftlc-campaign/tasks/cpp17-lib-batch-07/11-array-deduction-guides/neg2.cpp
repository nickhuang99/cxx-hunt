// negative: explicit element type with brace-init cannot use the deduction guide with a different count
#include <array>
int main() { std::array<short> c{3, 2, 1}; (void)c; return 0; }
