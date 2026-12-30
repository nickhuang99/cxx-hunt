#include <list>
#include <cstdio>
int main(){ std::list<int> a{3,1,2,1}; a.sort(); a.unique(); a.reverse(); a.push_front(0); a.push_back(9);
  std::list<int> b{7,8}; b.splice(b.begin(), a, a.begin()); a.merge(b);
  std::printf("n=%zu:", a.size()); for(int x: a) std::printf(" %d", x); std::printf("\n"); }
