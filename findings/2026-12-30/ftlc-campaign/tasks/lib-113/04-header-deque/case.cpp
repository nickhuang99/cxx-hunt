#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2,3}; d.push_front(0); d.pop_back();
  std::printf("%zu %d %d\n", d.size(), d.front(), d.back()); }
