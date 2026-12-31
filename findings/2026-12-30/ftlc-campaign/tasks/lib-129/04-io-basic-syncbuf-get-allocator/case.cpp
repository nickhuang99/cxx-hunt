#include <syncstream>
#include <cstdio>
int main(){
  std::syncbuf sb;
  auto a = sb.get_allocator();
  (void)a;
  std::printf("%d\n", sizeof(a) > 0 ? 1 : 0);
  return 0;
}
