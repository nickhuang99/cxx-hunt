// neg: int* has no common reference with int (common_reference_with<int, int*> is false).
#include <concepts>
template <std::common_reference_with<int> T> int take(T) { return 0; }
int main() { int* p = nullptr; return take(p); }
