// DUPLICATE of lib-077/19-string-wide (same page 'string/wide', re-run in this batch)
// string/wide — null-terminated wide strings: wcslen/wcscmp/wcsncpy/wcschr/wmemcmp (C++11 [cwchar])
#include <cwchar>
#include <cstdio>
int main(){
  const wchar_t* a=L"hello"; const wchar_t* b=L"help";
  wchar_t buf[8]={0}; std::wcsncpy(buf,a,3);
  std::printf("len=%zu cmp=%d nc=%ls\n", std::wcslen(a), (int)(std::wcscmp(a,b)>0), buf);
  std::printf("chr=%d\n", (int)(std::wcschr(a,L'l')-a));
  std::printf("ncat=%ls\n", std::wcscat(buf,L"!"));
  return 0;
}
