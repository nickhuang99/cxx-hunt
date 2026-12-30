// Customization point object (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cpo.html
#include <ranges>
#include <iterator>
#include <cstdio>
struct I { int value = 7;
  const int& operator*() const { return value; }
  friend int iter_move(I&) { return 1; }
  friend int iter_move(const I&) { return 2; }
  friend int iter_move(I&&) { return 3; } };
struct J { int* p; int& operator*() const { return *p; }
  friend void iter_swap(J& a, J& b) { int t = *a.p; *a.p = *b.p; *b.p = t; *a.p += 100; }
  friend void iter_swap(const J& a, const J& b) { int t = *a.p; *a.p = *b.p; *b.p = t; } };
struct NoReadable { int v; };
template <class T> concept HasIterSwap = requires(T a, T b) { std::ranges::iter_swap(a, b); };
int main(){
  I i; const I c;
  printf("move=%d %d %d\n", std::ranges::iter_move(i), std::ranges::iter_move(c), std::ranges::iter_move(I{}));
  int x = 1, y = 2; J a{&x}, b{&y};
  std::ranges::iter_swap(a, b);
  printf("swap=%d %d\n", x, y);
  int u = 1, v = 2; std::ranges::swap(u, v);
  int arr[3] = {4, 5, 6};
  printf("cpo=%d %d %d %ld\n", u, v, arr[2], (long)std::ranges::size(arr));
  printf("constrained=%d\n", (int)HasIterSwap<NoReadable>);
  return 0; }
