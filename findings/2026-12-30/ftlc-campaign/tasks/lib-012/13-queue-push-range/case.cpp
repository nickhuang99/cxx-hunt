#include <queue>
#include <vector>
#include <cstdio>
int main(){ std::queue<int> q; std::vector<int> v{4,5,6};
  q.push_range(v);
  printf("%zu %d %d\n", q.size(), q.front(), q.back()); }
