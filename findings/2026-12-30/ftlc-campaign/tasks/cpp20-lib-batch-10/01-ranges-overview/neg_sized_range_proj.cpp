#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
int main(){
  auto rng = std::views::empty<int>;
  auto r = std::ranges::minmax_element(rng);
  std::cout<<(r.min==r.max)<<" "<<std::ranges::distance(rng)<<"\n";
  // views are not borrowed: algorithm on temporary view must be rejected in C++20? (non-common)
  auto it = std::ranges::find(rng, 1);
  std::cout<<(it==rng.end())<<"\n";}
