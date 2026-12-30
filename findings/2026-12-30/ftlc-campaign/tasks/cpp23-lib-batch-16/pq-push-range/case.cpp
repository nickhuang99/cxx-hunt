#include <queue>
#include <vector>
#include <functional>
#include <cstdio>
int main(){
  std::priority_queue<int> q; q.push(1); q.push_range(std::vector<int>{4,2,9,0});
  std::printf("sz=%zu top=%d:", q.size(), q.top());
  while(!q.empty()){ std::printf(" %d", q.top()); q.pop(); }
  std::printf("\n");
  std::priority_queue<int,std::vector<int>,std::greater<int>> g;
  g.push_range(std::vector<int>{3,1,2});
  std::printf("g_top=%d g_sz=%zu\n", g.top(), g.size());
}
