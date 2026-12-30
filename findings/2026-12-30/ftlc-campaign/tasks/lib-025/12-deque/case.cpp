#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{2,3}; d.push_front(1); d.push_back(4);
  printf("%zu %d %d %d\n", d.size(), d.front(), d[1], d.back()); }
