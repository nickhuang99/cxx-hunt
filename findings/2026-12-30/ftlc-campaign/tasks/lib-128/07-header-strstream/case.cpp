#include <strstream>
#include <cstdio>
int main(){
  char buf[32];
  std::ostrstream os(buf, sizeof buf);
  os << 42 << std::ends;
  std::istrstream is(buf);
  int x = 0; is >> x;
  std::printf("%d\n", x);
  return 0;
}
