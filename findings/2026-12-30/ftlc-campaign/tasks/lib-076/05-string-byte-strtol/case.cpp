// string/byte/strtol — std::strtol / strtoll with base 0/8/10/16 and ERANGE (C++11 [cstdlib])
#include <cstdlib>
#include <cerrno>
#include <cstdio>
int main(){
  char* end;
  errno=0; long v=std::strtol("  -0x1f rest",&end,0);
  std::printf("v=%ld rest=[%s] errno=%d\n", v, end, errno);
  errno=0; long long w=std::strtoll("9223372036854775807",&end,10);
  std::printf("ll=%lld errno=%d\n", w, errno);
  errno=0; long o=std::strtol("08",&end,8);
  std::printf("oct=%ld rest=[%s] errno=%d\n", o, end, errno);
  errno=0; long ov=std::strtol("99999999999999999999999",&end,10);
  std::printf("ov=%ld erange=%d\n", ov, errno==ERANGE);
  return 0;
}
