#include <deque>
#include <cstdio>
int main(){
  std::deque<int> d;
  d.push_back(1); d.push_front(0); d.push_back(2);
  d.pop_front();
  std::printf("%zu %d %d\n", d.size(), d.front(), d.back());
  return 0;
}
