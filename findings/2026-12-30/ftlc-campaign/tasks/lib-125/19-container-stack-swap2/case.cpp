#include <stack>
#include <cstdio>
int main(){
  std::stack<int> a, b;
  a.push(1); b.push(2); b.push(3);
  swap(a, b);
  std::printf("%zu %d %zu\n", a.size(), a.top(), b.size());
  return 0;
}
