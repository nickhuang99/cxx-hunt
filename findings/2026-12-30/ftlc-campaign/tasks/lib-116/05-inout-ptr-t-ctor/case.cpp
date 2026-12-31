#include <memory>
#include <cstdio>
struct S { std::unique_ptr<int> p; explicit S(int v): p(new int(v)){} };
int main(){ S s(3); std::inout_ptr_t<S> ip(s);
  std::printf("%d %d\n", (int)(ip.get()==s.p.get()), *s.p); }
