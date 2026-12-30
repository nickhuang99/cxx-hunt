// utility/functional/mem fn — std::mem_fn (C++11 [func.memfn])
#include <functional>
#include <vector>
#include <string>
#include <cstdio>
#include <algorithm>
struct P { int v; int twice() const { return v*2; } };
int main(){
  P p{21};
  auto m1=std::mem_fn(&P::twice);
  auto m2=std::mem_fn(&P::v);
  std::printf("r=%d v=%d\n", m1(p), m2(p));
  std::vector<P> vs{{1},{2},{3}};
  int s=0; for(auto& x: vs) s += m1(x);
  std::printf("sum=%d ptr=%d\n", s, m1(&p));
  return 0;
}
