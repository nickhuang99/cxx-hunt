// std::queue (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/queue.html
#include <queue>
#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2}; std::queue<int> q(d); q.push(3); q.push(4);
  std::size_t s1 = q.size(); printf("%zu %d %d", s1, q.front(), q.back()); q.pop();
  printf(" %d %zu\n", q.front(), q.size()); return 0; }
