#include <span>
int main() { int a[3] = {1, 2, 3}; std::span<int, 2> s(a); (void)s; }
