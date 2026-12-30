#include <algorithm>
#include <vector>
#include <string>
struct S{int k;};
int main(){std::vector<S> v{{1}};
  auto it=std::ranges::find(v, 1, [](S&s){return s.k;});
  return (int)(it==v.end());}
