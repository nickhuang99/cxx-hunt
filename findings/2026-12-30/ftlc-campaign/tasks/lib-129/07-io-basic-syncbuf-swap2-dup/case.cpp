#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> a, b; a.set_emit_on_sync(true);
  swap(a, b); std::printf("a=%d\n", (int)a.emit());
  a.swap(b); std::printf("done\n"); }
