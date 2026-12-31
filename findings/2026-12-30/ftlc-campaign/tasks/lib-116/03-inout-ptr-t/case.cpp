#include <memory>
#include <cstdio>
struct S { std::unique_ptr<int> p; ~S(){} int* raw(){ return p.get(); } };
int main(){ S s{std::make_unique<int>(4)};
  { auto ip = std::inout_ptr(s); std::printf("%d %d\n", (int)(ip.get()==s.p.get()), *s.p); }
  std::printf("after=%d\n", s.p ? *s.p : -1); }
