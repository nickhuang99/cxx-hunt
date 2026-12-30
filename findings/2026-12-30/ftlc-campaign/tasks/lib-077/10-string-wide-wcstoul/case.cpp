// string/wide/wcstoul — std::wcstoul / wcstoull (C++11 [cwchar])
#include <cwchar>
#include <cerrno>
#include <cstdio>
int main(){
  wchar_t* end; errno=0;
  unsigned long u=std::wcstoul(L"ff",&end,16);
  errno=0; unsigned long long uu=std::wcstoull(L"18446744073709551615",&end,10);
  std::printf("u=%lu uu=%llu errno=%d\n", u, uu, errno);
  errno=0; unsigned long big=std::wcstoul(L"99999999999999999999999",&end,10);
  std::printf("big=%lu erange=%d\n", big, errno==ERANGE);
  return 0;
}
