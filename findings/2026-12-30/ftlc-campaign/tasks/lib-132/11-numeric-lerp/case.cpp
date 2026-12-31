#include <cmath>
#include <cstdio>
int main(){
  double r = std::lerp(0.0, 10.0, 0.5);
  std::printf("%d\n", r == 5.0 ? 1 : 0);
  return 0;
}
