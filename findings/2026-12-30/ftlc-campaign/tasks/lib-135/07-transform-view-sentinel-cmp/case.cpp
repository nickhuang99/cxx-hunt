#include <ranges>
#include <sstream>
#include <cstdio>
int main(){
  std::istringstream is("1 2 3");
  std::ranges::basic_istream_view<int,char> iv(is);
  auto t = std::views::transform(iv, [](int x){ return x * 10; });
  int s = 0; for (int x : t) s += x;
  auto it = t.begin();
  std::printf("s=%d\n", s);
}
