#include <queue>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2}; std::priority_queue<int> q(std::less<int>(), v);
  std::printf("%zu %d\n", q.size(), q.top()); }
