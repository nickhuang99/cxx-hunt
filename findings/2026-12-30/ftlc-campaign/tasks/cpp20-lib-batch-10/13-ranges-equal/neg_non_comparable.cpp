#include <algorithm>
#include <vector>
struct A{int v;};
int main(){std::vector<A> a{{1}},b{{1}};
  return std::ranges::equal(a,b);}
