#include <sstream>
#include <memory>
#include <cstdio>
int main(){
  std::stringbuf sb;
  auto a = sb.get_allocator();
  (void)a;
  std::printf("%d\n", sizeof(a) > 0 ? 1 : 0);
  return 0;
}
