#include <syncstream>
#include <cstdio>
int main(){
  std::syncbuf sb;
  const char* s = "abc";
  sb.sputn(s, 3);
  bool r = sb.sync();
  std::printf("%d %d\n", r ? 1 : 0, (int)sb.str().size());
  return 0;
}
