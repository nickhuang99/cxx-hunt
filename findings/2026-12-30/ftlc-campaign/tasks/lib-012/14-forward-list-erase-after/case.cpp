#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2,3,4};
  auto it = f.erase_after(f.begin());
  printf("%d\n", *it); }
