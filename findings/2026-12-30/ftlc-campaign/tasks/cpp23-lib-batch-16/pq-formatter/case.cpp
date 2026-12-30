#include <queue>
#include <format>
#include <cstdio>
int main(){
  std::priority_queue<int> q; q.push(1); q.push(3); q.push(2);
  std::string s = std::format("{}", q);
  std::printf("[%s]\n", s.c_str());
  std::priority_queue<int,std::vector<int>,std::greater<int>> g; g.push(1); g.push(3);
  std::printf("[%s]\n", std::format("{:n:>2}", g).c_str());
}
