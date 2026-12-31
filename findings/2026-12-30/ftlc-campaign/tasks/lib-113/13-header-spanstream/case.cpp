#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::ospanstream os(buf); os << 123 << ' ' << 45;
  int a=0,b=0; std::ispanstream is(buf); is >> a >> b; std::printf("%d %d\n", a, b); }
