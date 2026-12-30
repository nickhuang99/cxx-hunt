#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2,3}; f.push_front(0);
  printf("%d %zu\n", f.front(), (size_t)std::distance(f.begin(), f.end())); }
