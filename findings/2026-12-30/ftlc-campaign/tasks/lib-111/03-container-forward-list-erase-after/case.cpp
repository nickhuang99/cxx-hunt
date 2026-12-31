#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2,3,4}; f.erase_after(f.begin());
  std::printf("%d\n", *std::next(f.begin())); }
