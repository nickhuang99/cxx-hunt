#include <new>
#include <cstdio>
int main(){
  alignas(16) unsigned char buf[32];
  int* p = new (buf) int(7);
  std::printf("%d %d\n", *p, (int)(std::launder(p) == p));
  return 0;
}
