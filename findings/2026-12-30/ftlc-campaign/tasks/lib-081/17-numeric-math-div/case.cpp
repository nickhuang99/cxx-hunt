// DUPLICATE of lib-081/06-numeric-math-div (same page 'numeric/math/div', re-run in this batch)

// numeric/math/div — std::div / ldiv / lldiv / imaxdiv (C++11 [cstdlib])
#include <cstdlib>
#include <cinttypes>
#include <cstdio>
int main(){
  std::div_t d=std::div(17,5);
  std::ldiv_t l=std::ldiv(-17,5);
  std::lldiv_t ll=std::lldiv(17,-5);
  std::imaxdiv_t im=std::imaxdiv(100,7);
  std::printf("d=%d,%d l=%ld,%ld ll=%lld,%lld im=%jd,%jd\n", d.quot, d.rem, l.quot, l.rem, ll.quot, ll.rem, im.quot, im.rem);
  std::printf("neg=%d,%d\n", std::div(-17,5).quot, std::div(-17,5).rem);
  return 0;
}
