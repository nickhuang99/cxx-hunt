// utility/program/quick exit — std::quick_exit: runs at_quick_exit handlers, skips static dtors/atexit (C++11 [cstdlib])
#include <cstdlib>
#include <cstdio>
static void h(){ std::fputs("quick-handler\n", stdout); std::fflush(stdout); }
int main(){
  std::atexit([]{ std::fputs("atexit-should-not-run\n", stdout); });
  std::at_quick_exit(h);
  std::fflush(stdout);
  std::quick_exit(0);
  return 1;
}
