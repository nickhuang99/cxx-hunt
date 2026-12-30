// utility/bitset/hash — std::hash<std::bitset<N>> (C++11 [bitset.hash])
#include <bitset>
#include <functional>
#include <cstdio>
int main(){
  std::bitset<8> b("10110000"), c(b);
  std::hash<std::bitset<8>> h;
  std::printf("same=%d ne=%d\n", h(b)==h(c), h(b)!=h(std::bitset<8>("00000000")) || h(b)==h(std::bitset<8>()));
  std::printf("sz=%zu\n", sizeof(h));
  return 0;
}
