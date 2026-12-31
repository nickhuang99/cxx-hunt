#include <queue>
#include <cstdio>
int main(){
  std::queue<int> a, b;
  a.push(1); b.push(2); b.push(3);
  swap(a, b);
  std::printf("%zu %d %zu %d\n", a.size(), a.back(), b.size(), b.back());
  return 0;
}
