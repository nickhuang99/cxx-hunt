#include <queue>
#include <vector>
#include <cstdio>
int main(){ std::priority_queue<int> q; std::vector<int> v{3,1,2};
  q.push_range(v);
  printf("%zu %d\n", q.size(), q.top()); }
