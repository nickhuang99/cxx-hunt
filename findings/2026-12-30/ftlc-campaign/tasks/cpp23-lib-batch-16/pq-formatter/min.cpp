#include <queue>
#include <format>
#include <cstdio>
int main(){ std::priority_queue<int> q; q.push(1); q.push(3); q.push(2);
  std::printf("[%s]\n", std::format("{}", q).c_str()); }
