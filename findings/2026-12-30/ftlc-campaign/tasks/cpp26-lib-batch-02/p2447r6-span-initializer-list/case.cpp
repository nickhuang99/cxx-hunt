#include <span>
#include <cstdio>
#include <initializer_list>
int main(){
  // P2447R6: span constructor from initializer_list (explicit)
  std::span<const int> s({1, 2, 3});
  std::span<const int> e(std::initializer_list<int>{4, 5});
  printf("%zu %d %d %d\n", s.size(), s[0], s[1], s[2]);
  printf("%zu %d %d\n", e.size(), e[0], e[1]);
}
