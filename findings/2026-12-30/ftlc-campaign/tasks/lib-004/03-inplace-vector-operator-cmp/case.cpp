#include <inplace_vector>
#include <compare>
#include <cstdio>
int main(){ std::inplace_vector<int,4> a{1,2}, b{1,3}, c{1,2};
  printf("%d %d %d\n", (int)(a == c), (int)(a < b), (int)((a <=> b) < 0)); }
