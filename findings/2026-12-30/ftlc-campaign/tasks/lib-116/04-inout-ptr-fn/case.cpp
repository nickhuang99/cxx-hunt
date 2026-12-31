#include <memory>
#include <cstdio>
struct S { std::unique_ptr<int> p; explicit S(int v): p(new int(v)){} };
int main(){ S s(9); auto ip = std::inout_ptr(s);
  std::printf("%d %d\n", (int)(ip.get()==s.p.get()), *s.p); }
