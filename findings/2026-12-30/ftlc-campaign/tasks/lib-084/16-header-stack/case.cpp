// header/stack — <stack>: LIFO container adapter (C++11)
#include <stack>
#include <vector>
#include <cstdio>
int main(){
  std::stack<int> s; s.push(1); s.push(2);
  std::printf("top=%d size=%zu empty=%d\n", s.top(), s.size(), (int)s.empty());
  s.pop(); std::printf("after=%d\n", s.top());
  std::stack<int, std::vector<int>> v; v.push(9); std::printf("vec=%d\n", v.top());
  return 0;
}
