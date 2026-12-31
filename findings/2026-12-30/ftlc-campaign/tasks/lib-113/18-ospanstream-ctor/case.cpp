#include <spanstream>
#include <cstdio>
#include <span>
int main(){ char buf[16]{}; std::span<char> sp(buf); std::ospanstream b(sp); std::ospanstream c(std::move(b));
  c << 8; std::printf("%d %d %d\n", (int)(c.span().data()==buf), (int)buf[0], (int)c.span().size()); }
