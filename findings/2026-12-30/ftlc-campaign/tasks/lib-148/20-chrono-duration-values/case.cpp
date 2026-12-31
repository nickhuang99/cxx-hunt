#include <chrono>
#include <cstdio>
int main(){
  using D = std::chrono::duration<int>;
  std::printf("%d %d %d\n", D::zero().count(), D::max().count() > 0, D::min().count() < 0);
}
