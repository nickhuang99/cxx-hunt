// utility library (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility.html
#include <utility>
#include <cstdio>
int main(){ std::pair<int,const char*> p = std::make_pair(3, "ab"); int x = 1; int y = std::exchange(x, 5);
  std::pair<int,int> q = std::move(p) .first == 3 ? std::make_pair(1,2) : std::make_pair(0,0);
  printf("%d %s %d %d %d %d\n", p.first+1, p.second, x, y, q.first, q.second); return 0; }
