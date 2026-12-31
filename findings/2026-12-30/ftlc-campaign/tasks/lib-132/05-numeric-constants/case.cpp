#include <numbers>
#include <cstdio>
int main(){
  double p = std::numbers::pi;
  std::printf("%d %d\n", p > 3.14 ? 1 : 0, std::numbers::sqrt2 > 1.41 ? 1 : 0);
  return 0;
}
