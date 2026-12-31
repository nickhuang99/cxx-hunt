#include <spanstream>
#include <cstdio>
int main(){ char buf[16]{}; std::ospanstream a(buf); auto* p = a.rdbuf(); p->sputn("abc", 3);
  std::printf("%d %d %d\n", (int)(p != nullptr), (int)a.span().size(), (int)buf[1]); }
