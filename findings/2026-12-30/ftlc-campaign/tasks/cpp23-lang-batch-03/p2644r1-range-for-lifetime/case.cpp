// P2644R1/P2718R0/CWG2659 extending lifetime of temporaries in range-for initializer
#include <cstdio>
#include <vector>
struct R { const int* p; const int* begin() const { return p; } const int* end() const { return p + 3; } };
R make() { static int a[3] = {10,20,30}; return R{a}; }
struct P { int a, b; };
int main() {
  int sum = 0;
  for (int x : make()) sum += x;               // temporary R lives for the whole loop (C++23)
  std::vector<int> v;
  for (int x : std::vector<int>{1,2,3,4}) v.push_back(x);  // temporary vector lives the whole loop
  int s2 = 0;
  for (auto [a,b] : std::vector<P>{{1,2},{3,4}}) s2 += a * b;
  std::printf("%d %zu %d\n", sum, v.size(), s2);
}
