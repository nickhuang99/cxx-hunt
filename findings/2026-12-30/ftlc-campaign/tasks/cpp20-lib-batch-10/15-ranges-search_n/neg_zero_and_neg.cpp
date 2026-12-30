#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
int main(){std::vector<int> v{1,2,2,3};
  auto r0=std::ranges::search_n(v, std::ranges::distance(v), 2);
  std::cout<<(r0.begin()==v.end())<<"\n";
  auto r1=std::ranges::search_n(v, -1, 2);
  std::cout<<(r1.begin()-v.begin())<<" "<<(r1.end()-v.begin())<<"\n";}
