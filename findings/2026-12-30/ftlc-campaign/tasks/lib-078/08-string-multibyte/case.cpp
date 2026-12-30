// DUPLICATE of lib-076/14-string-multibyte (same page 'string/multibyte', re-run in this batch)
// string/multibyte — null-terminated multibyte strings: mbrlen / mbtowc / mblen (C++11 [c.strings])
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cwchar>
int main(){
  std::mbstate_t st={}; char s[]="xy";
  size_t n=std::mbrlen(s,2,&st);
  wchar_t wc=0; int k=std::mbtowc(&wc,s,2);
  std::mbtowc(0,0,0);  // reset internal state
  int m=std::mblen("A",1);
  std::printf("mbrlen=%zu mbtowc=%d wc=%d mblen=%d\n", n, k, (int)wc, m);
  return 0;
}
