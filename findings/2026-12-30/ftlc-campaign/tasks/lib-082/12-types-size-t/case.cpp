// types/size t — std::size_t unsigned, sizeof-aligned (C++11 [cstddef.syn])
#include <cstddef>
#include <cstdio>
#include <type_traits>
int main(){
  std::size_t s=sizeof(int);
  std::printf("s=%zu max=%d uns=%d\n", s, (int)(std::size_t(-1) > 0), (int)std::is_unsigned<std::size_t>::value);
  int a[4]; std::printf("elem=%zu\n", sizeof(a)/sizeof(a[0]));
  return 0;
}
