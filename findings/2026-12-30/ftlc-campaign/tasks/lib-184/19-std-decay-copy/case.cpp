#include <ranges>
#include <cstdio>
int main(){
  int x = 5;
  auto c = std::ranges::decay_copy(x);
  std::printf("%d\n", c);
}
