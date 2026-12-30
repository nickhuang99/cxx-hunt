#include <debugging>
#include <cstdio>
int main(){
  // P2546R5/P2810R4: <debugging> in hosted builds
  bool d = std::is_debugger_present();
  std::breakpoint_if_debugging();
  printf("dbg=%d\n", (int)d);
}
