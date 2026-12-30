// DUPLICATE of lib-077/07-string-wide-iswblank (same page 'string/wide/iswblank', re-run in this batch)

// string/wide/iswblank — std::iswblank (C++11 [cwctype]/C99)
#include <cwctype>
#include <cstdio>
int main(){
  std::printf("sp=%d tab=%d nl=%d alpha=%d eof=%d\n", std::iswblank(L' ')!=0, std::iswblank(L'\t')!=0,
      std::iswblank(L'\n')!=0, std::iswblank(L'a')!=0, std::iswblank(WEOF)==0);
  std::printf("vtab=%d nul=%d\n", std::iswblank(L'\v')!=0, std::iswblank(L'\0')!=0);
  return 0;
}
