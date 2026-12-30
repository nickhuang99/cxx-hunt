// stride_view::iterator::operator+= / operator-= (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/iterator/operator_arith2.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,10,20,30,40,50}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin(); it += 2; int a = *it; it -= 1; int b = *it;
  printf("%d %d %ld\n", a, b, (long)(sv.end() - sv.begin())); return 0; }
