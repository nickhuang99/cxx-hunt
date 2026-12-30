#include <algorithm>
#include <vector>
int main(){std::vector<int> d(2);
  const std::vector<int> s{1,2};
  auto r=std::ranges::copy_if(s, d.begin(), [](int x){return x>0;});
  return (int)(r.out-d.begin());}
