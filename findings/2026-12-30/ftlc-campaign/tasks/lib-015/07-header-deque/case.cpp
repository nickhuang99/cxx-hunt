#include <deque>
#include <cstdio>
int main(){
  std::deque<int> d;
  d.push_back(2);
  d.push_front(1);
  d.push_back(3);
  int s = 0;
  for (int x : d) s += x;
  printf("%zu %d %d %d\n", d.size(), d[0], d[2], s);
}
