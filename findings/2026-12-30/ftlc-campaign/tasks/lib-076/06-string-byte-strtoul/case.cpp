// string/byte/strtoul — std::strtoul / strtoull wrap-around and ERANGE (C++11 [cstdlib])
#include <cstdlib>
#include <cerrno>
#include <cstdio>
int main(){
  char* end; errno=0;
  unsigned long v=std::strtoul("-1",&end,10);
  std::printf("negwrap=%d errno=%d\n", v==~0UL, errno);
  errno=0; unsigned long long w=std::strtoull("0xffffffffffffffff",&end,16);
  std::printf("ull=%llu errno=%d\n", w, errno);
  errno=0; unsigned long long big=std::strtoull("99999999999999999999999",&end,10);
  std::printf("ov=%llu erange=%d\n", big, errno==ERANGE);
  return 0;
}
