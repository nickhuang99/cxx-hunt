#include <cmath>
#include <cstdio>
int main(){
  std::printf("%.2f %.2f %.2f %.2f\n", std::lerp(1.0, 3.0, 0.5), std::lerp(1.0, 3.0, 0.0),
              std::lerp(1.0, 3.0, 1.0), std::lerp(2.0, 10.0, 0.25));
  std::printf("%.2f %.2f\n", std::lerp(1.0f, 3.0f, 0.5f), std::lerp(-1.0, 1.0, 0.5));
}
