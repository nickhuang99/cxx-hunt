#include <ranges>
#include <cstdio>
struct J {
  int* p;
  int& operator*() const { return *p; }
  friend void iter_swap(J& a, J& b) { int t = *a.p; *a.p = *b.p; *b.p = t; *a.p += 100; }
  friend void iter_swap(const J& a, const J& b) { int t = *a.p; *a.p = *b.p; *b.p = t; }
};
int main() { int x = 1, y = 2; J a{&x}, b{&y}; std::ranges::iter_swap(a, b); printf("swap=%d %d\n", x, y); return 0; }
