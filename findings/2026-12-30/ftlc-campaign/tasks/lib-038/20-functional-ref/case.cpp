#include <functional>
#include <cstdio>
void inc(int& x){ ++x; }
int main(){ int x = 1; auto r = std::ref(x); r.get() = 5; inc(r);
  std::cref(r); printf("%d %d\n", x, r.get()); }
