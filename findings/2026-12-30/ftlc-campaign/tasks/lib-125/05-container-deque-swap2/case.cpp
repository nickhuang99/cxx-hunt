#include <deque>
#include <cstdio>
int main(){
  std::deque<int> a{1,2}, b{3,4,5};
  swap(a, b);
  std::printf("%zu %d %zu %d\n", a.size(), a.back(), b.size(), b.front());
  return 0;
}
