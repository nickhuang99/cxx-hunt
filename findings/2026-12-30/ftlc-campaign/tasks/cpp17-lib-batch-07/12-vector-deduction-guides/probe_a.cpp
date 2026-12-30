// probe A: braced list mixing int and double — the value_type must be double (widening list-init)
#include <vector>
int main() { std::vector v{1, 2.0}; return v.size() == 2 ? 0 : 1; }
