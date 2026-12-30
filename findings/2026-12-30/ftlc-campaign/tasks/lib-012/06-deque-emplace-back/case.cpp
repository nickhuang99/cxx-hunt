#include <deque>
#include <cstdio>
int main(){ std::deque<int> d; d.emplace_back(3); d.push_back(4);
  printf("%zu %d\n", d.size(), d.back()); }
