// neg: int and void* have no common type/common reference.
#include <concepts>
template <std::common_with<int> T> int take(T) { return 0; }
int main() { void* p = nullptr; return take(p); }
