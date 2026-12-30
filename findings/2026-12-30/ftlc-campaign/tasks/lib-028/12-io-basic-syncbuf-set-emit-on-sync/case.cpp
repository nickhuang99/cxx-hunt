#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> sb; sb.set_emit_on_sync(true);
  std::printf("emitted_start=%d\n", (int)sb.emit());
  std::basic_syncbuf<char> s2; s2.set_emit_on_sync(false); std::printf("emit2=%d\n", (int)s2.emit()); }
