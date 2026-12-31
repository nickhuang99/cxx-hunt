#include <memory>
#include <cstdio>
struct S { std::unique_ptr<int> p; explicit S(int v): p(new int(v)){} };
int main(){ S s(1);
  { auto ip = std::inout_ptr(s); (void)ip; }
  std::printf("%d\n", s.p ? *s.p : -1); }
