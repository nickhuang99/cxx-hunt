#include <bit>
#include <cstdio>
int main(){
  std::printf("%d %d\n", std::bit_width(5u), std::bit_width(0u));
  return 0;
}
