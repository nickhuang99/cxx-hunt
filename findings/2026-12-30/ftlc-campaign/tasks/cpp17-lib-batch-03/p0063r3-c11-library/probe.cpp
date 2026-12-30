// probe: quick_exit(3) exit status, at_quick_exit callback
#include <cstdlib>
#include <cstdio>
static void bye() { std::printf("at_quick_exit\n"); }
int main(){
  std::at_quick_exit(bye);
  std::printf("before\n");
  std::fflush(stdout);
  std::quick_exit(3);
}
