#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2,3}; d.assign(4, 7);
  printf("%zu %d %d\n", d.size(), d.front(), d.back()); }
