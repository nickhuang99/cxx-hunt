// std::priority_queue (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/priority_queue/priority_queue.html
#include <queue>
#include <vector>
#include <functional>
#include <cstdio>
int main(){ std::priority_queue<int> pq; for (int x : {3,1,4,1,5}) pq.push(x);
  std::priority_queue<int, std::vector<int>, std::greater<int>> mn; for (int x : {3,1,4,1,5}) mn.push(x);
  printf("%zu %d", pq.size(), pq.top()); while (!pq.empty()) { printf(" %d", pq.top()); pq.pop(); }
  printf(" |"); while (!mn.empty()) { printf(" %d", mn.top()); mn.pop(); } printf("\n"); return 0; }
