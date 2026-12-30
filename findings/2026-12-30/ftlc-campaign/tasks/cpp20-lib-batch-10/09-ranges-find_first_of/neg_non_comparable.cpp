#include <algorithm>
#include <vector>
struct A{int v;};
struct B{int v;};
int main(){std::vector<A> a{{1}}; std::vector<B> b{{1}};
  auto it=std::ranges::find_first_of(a,b); return (int)(it==a.end());}
