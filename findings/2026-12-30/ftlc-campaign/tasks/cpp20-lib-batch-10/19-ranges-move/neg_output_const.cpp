#include <algorithm>
#include <vector>
int main(){std::vector<int> s{1,2}; const std::vector<int> d(2,0);
  auto r=std::ranges::move(s.begin(), s.end(), d.begin());
  return (int)(r.out-d.begin());}
