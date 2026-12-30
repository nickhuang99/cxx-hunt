#include <algorithm>
#include <vector>
#include <iostream>
int main(){std::vector<int> v{1,2,3}; int c=0;
  auto r=std::ranges::for_each_n(v.begin(), -1, [&](int){++c;});
  std::cout<<c<<" "<<(r.in-v.begin())<<"\n";}
