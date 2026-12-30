// DUPLICATE of lib-077/11-string-wide-wcstoimax (same page 'string/wide/wcstoimax', re-run in this batch)

// string/wide/wcstoimax — std::wcstoimax / wcstoumax (C++11 [cwchar])
#include <cwchar>
#include <cinttypes>
#include <cerrno>
#include <cstdio>
int main(){
  wchar_t* end;
  intmax_t a=std::wcstoimax(L"-1234567890123",&end,10);
  uintmax_t b=std::wcstoumax(L"18446744073709551615",&end,10);
  std::printf("a=%jd b=%ju\n", a, b);
  errno=0; intmax_t c=std::wcstoimax(L"zzz",&end,10);
  std::printf("c=%jd end0=%d erange=%d\n", c, (int)(*end), errno==ERANGE);
  return 0;
}
