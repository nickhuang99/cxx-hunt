#include <ranges>
#include <sstream>
#include <cstdio>
int main(){
  std::istringstream is("1 2 3 4 5");
  std::ranges::basic_istream_view<int,char> iv(is);
  auto t = std::views::take(iv, 2);
  int s = 0, n = 0; for (int x : t) { s += x; ++n; }
  std::printf("n=%d s=%d\n", n, s);
}
