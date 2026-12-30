#include <algorithm>
#include <vector>
#include <iostream>
int main(){std::vector<int> v{1,2,3}, d(3,0);
  auto r=std::ranges::copy_n(v.begin(), -1, d.begin());
  std::cout<<(r.in-v.begin())<<" "<<(r.out-d.begin())<<"\n";}
