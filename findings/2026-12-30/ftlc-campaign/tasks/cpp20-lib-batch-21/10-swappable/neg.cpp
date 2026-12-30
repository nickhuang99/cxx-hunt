// neg: const int is not std::swappable (cannot assign through const lvalue).
#include <concepts>
template <std::swappable T> void flip(T& a, T& b) { using std::swap; swap(a, b); }
int main() { const int a = 1, b = 2; flip(a, b); return 0; }
