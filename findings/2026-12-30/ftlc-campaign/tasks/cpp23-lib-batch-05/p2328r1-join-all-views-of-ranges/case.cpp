// P2328R1: views::join joins all ranges (incl. transform_view producing prvalue containers)
#include <ranges>
#include <string>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::string> v{"ab","cd"};
  auto j = v | std::views::transform([](std::string s){ return s + "!"; }) | std::views::join;
  int n = 0; for (char c : j) { printf("%c", c); ++n; }
  printf(" n=%d\n", n);
  auto j2 = std::views::join(std::vector<std::string>{"xy","z"});
  int m = 0; for (char c : j2) { (void)c; ++m; }
  printf("m=%d\n", m);
}
