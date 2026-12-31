#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,4}; d.insert(d.begin() + 1, 3);
  printf("%zu %d %d\n", d.size(), d[1], d[2]); }
