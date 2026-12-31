#include <bitset>
#include <cstdio>
int main(){
  std::bitset<8> b{5};
  std::printf("%zu %d %d\n", b.count(), b.test(0) ? 1 : 0, b.test(1) ? 1 : 0);
  return 0;
}
