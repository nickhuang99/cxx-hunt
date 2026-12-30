#include <ranges>
#include <sstream>
#include <cstdio>
int main(){
  std::istringstream in("10 20 30 x");
  std::ranges::basic_istream_view<int, char> v{in};
  int sum = 0, n = 0;
  for (int x : v) { sum += x; ++n; }
  std::istringstream in2("7 8");
  auto w = std::views::istream<int>(in2);
  int n2 = 0, s2 = 0;
  for (int x : w) { s2 += x; ++n2; }
  std::printf("%d %d %d %d\n", n, sum, n2, s2);
}
