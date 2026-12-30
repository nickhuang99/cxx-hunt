#include <stack>
#include <cstdio>
int main(){ std::stack<int> a, b; a.push(1); a.push(2); b.push(9);
  swap(a, b);
  printf("%zu %d %zu\n", a.size(), a.top(), b.size()); }
