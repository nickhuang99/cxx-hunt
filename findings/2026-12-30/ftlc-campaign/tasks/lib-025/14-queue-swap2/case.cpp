#include <queue>
#include <cstdio>
int main(){ std::queue<int> a, b; a.push(1); b.push(8); b.push(9);
  swap(a, b);
  printf("%zu %d %zu\n", a.size(), a.front(), b.size()); }
