#include <syncstream>
#include <cstdio>
int main(){
  std::syncbuf a, b;
  swap(a, b);
  std::printf("%d\n", sizeof(a) > 0 ? 1 : 0);
  return 0;
}
