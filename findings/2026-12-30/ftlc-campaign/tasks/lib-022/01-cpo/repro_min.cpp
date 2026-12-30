#include <iterator>
#include <cstdio>
struct I {
  int value = 7;
  const int& operator*() const { return value; }
  friend int iter_move(I&) { return 1; }
  friend int iter_move(const I&) { return 2; }
  friend int iter_move(I&&) { return 3; }
};
int main() {
  I i; const I c;
  printf("move=%d %d %d\n", std::ranges::iter_move(i), std::ranges::iter_move(c), std::ranges::iter_move(I{}));
  return 0;
}
