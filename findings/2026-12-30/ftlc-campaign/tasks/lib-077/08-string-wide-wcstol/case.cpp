// string/wide/wcstol — std::wcstol / wcstoll with base 0/16 and ERANGE (C++11 [cwchar])
#include <cwchar>
#include <cerrno>
#include <cstdio>
int main(){
  wchar_t* end; errno=0;
  long v=std::wcstol(L"  -0x1f rest",&end,0);
  std::printf("v=%ld rest=%d errno=%d\n", v, (int)(*end), errno);
  errno=0; long long w=std::wcstoll(L"9223372036854775807",&end,10);
  std::printf("ll=%lld errno=%d\n", w, errno);
  errno=0; long ov=std::wcstol(L"99999999999999999999999",&end,10);
  std::printf("ov=%ld erange=%d\n", ov, errno==ERANGE);
  return 0;
}
