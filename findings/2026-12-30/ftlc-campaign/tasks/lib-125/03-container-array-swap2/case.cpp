#include <array>
#include <cstdio>
int main(){
  std::array<int,3> a{1,2,3}, b{4,5,6};
  swap(a, b);
  std::printf("%d %d %d %d\n", a[0], a[2], b[0], b[2]);
  return 0;
}
