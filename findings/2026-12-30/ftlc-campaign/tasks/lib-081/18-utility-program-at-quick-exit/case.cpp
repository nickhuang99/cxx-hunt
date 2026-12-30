// utility/program/at quick exit — std::at_quick_exit (C++11 [cstdlib] 18.5)
#include <cstdlib>
#include <cstdio>
static int order=0;
static void h1(){ std::printf("h1 order=%d\n", order++); }
static void h2(){ std::printf("h2 order=%d\n", order++); }
int main(){
  int r1=std::at_quick_exit(h1), r2=std::at_quick_exit(h2);
  std::printf("reg=%d %d\n", r1, r2);
  std::fflush(stdout);
  std::quick_exit(0);
  return 1;
}
