#include <bit>
#include <cstdio>
int main(){
  printf("%d\n", (int)(std::endian::native == std::endian::little));
  printf("%d\n", (int)(std::endian::native == std::endian::big)); }
