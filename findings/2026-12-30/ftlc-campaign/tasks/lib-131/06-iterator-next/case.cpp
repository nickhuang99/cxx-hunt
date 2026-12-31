#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){ std::list<int> l{1,2,3,4}; auto it = l.begin();
  auto j = std::next(it, 2); auto k = std::next(it);
  std::printf("v=%d k=%d\n", *j, *k); std::vector<int> v{1,2,3}; std::printf("vn=%d\n", *std::next(v.begin(), 2)); }
