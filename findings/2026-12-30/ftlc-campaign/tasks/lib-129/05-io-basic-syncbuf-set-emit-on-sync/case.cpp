#include <syncstream>
#include <cstdio>
int main(){
  std::syncbuf sb;
  sb.set_emit_on_sync(true);
  std::printf("%d\n", sb.emit_on_sync() ? 1 : 0);
  return 0;
}
