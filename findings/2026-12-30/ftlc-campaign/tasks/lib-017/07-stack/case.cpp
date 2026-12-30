// std::stack (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack/stack.html
#include <stack>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::stack<int> s(v); s.push(3);
  std::size_t s1 = s.size(); int t1 = s.top();
  printf("%zu %d\n", s1, t1); return 0; }
