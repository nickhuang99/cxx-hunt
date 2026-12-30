// types/climits — C numeric limits interface: CHAR_BIT/INT_MAX/CHAR_MIN/UINT_MAX/SHRT_MAX/LONG_MAX (C++11 [climits])
#include <climits>
#include <cstdio>
int main(){
  std::printf("char_bit=%d\n", CHAR_BIT);
  std::printf("char=%d..%d schar=%d..%d uchar=%d\n", CHAR_MIN, CHAR_MAX, SCHAR_MIN, SCHAR_MAX, UCHAR_MAX);
  std::printf("short=%d,%d int=%d,%d uint=%u\n", SHRT_MIN, SHRT_MAX, INT_MIN, INT_MAX, UINT_MAX);
  std::printf("long_pos=%d longlong_pos=%d\n", LONG_MAX>0, LLONG_MAX>0);
  std::printf("mb_len_max=%d\n", MB_LEN_MAX);
  return 0;
}
