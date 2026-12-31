#include <ranges>
#include <sstream>
#include <cstdio>
int main(){
  std::istringstream is("1 2 3");
  int s = 0;
  for (int x : std::ranges::basic_istream_view<int, char>(is)) s += x;
  std::printf("%d\n", s);
  return 0;
}
