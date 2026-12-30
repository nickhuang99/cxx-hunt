// types/ptrdiff t — std::ptrdiff_t signed pointer difference (C++11 [cstddef.syn])
#include <cstddef>
#include <cstdio>
#include <type_traits>
int main(){
  int a[10]; std::ptrdiff_t d=&a[9]-&a[2];
  std::printf("d=%td sz=%zu sgn=%d\n", d, sizeof(std::ptrdiff_t), (int)std::is_signed<std::ptrdiff_t>::value);
  std::ptrdiff_t n=-5; std::printf("neg=%td\n", n);
  return 0;
}
