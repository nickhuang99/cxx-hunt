#include <vector>
#include <iostream>
// named requirement: ValueSwappable
struct S { int v; S(int x) : v(x) {} S& operator=(const S&) = default; };
int main() {
  std::vector<int> v{1, 2};
  std::iter_swap(v.begin(), v.begin() + 1);
  std::cout << v[0] << v[1] << "\n";
  return (v[0] == 2 && v[1] == 1) ? 0 : 1;
}
