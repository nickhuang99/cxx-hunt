#include <algorithm>
#include <vector>
#include <string>
struct S{int k;};
int main(){std::vector<S> v{{1}};
  std::ranges::for_each(v, [](std::string s){ return (int)s.size(); }, &S::k); return 0;}
