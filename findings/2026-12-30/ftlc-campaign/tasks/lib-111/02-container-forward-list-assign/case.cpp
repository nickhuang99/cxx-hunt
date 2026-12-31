#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2,3}; f.assign(4, 7);
  std::printf("%zu %d\n", (size_t)std::distance(f.begin(), f.end()), f.front()); }
