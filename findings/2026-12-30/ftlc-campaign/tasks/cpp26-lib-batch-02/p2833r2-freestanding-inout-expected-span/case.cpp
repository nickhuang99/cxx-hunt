// P2833R2: freestanding std::inout_ptr, <expected>, <span>
#include <memory>
#include <expected>
#include <span>
#include <cstdio>
void f(int** pp){ *pp = new int(99); }
int main(){
  std::expected<int, int> e = 42;
  int a[2] = {1, 2};
  std::span<const int> s(a);
  std::unique_ptr<int> p(new int(7));
  f(std::inout_ptr(p));
  printf("%d %zu %d\n", e.value(), s.size(), *p);
}
