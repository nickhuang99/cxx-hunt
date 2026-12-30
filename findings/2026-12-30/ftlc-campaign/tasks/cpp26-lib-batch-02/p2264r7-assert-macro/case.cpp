#include <cassert>
#include <cstdio>
int main(){
  int x = 5;
  // P2264R7: variadic assert with a format message
  assert(x == 5, "x={} ok", x);
  printf("passed\n");
  assert(x == 6, "x={} boom", x);   // must abort
  printf("unreachable\n");
}
