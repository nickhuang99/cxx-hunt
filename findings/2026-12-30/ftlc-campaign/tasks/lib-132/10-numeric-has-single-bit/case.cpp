#include <bit>
#include <cstdio>
int main(){
  std::printf("%d %d\n", std::has_single_bit(8u) ? 1 : 0, std::has_single_bit(7u) ? 1 : 0);
  return 0;
}
