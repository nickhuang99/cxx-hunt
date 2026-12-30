// std::empty (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/empty.html
#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v; int a[2]={1,2};
  printf("%d %d\n", (int)std::empty(v), (int)std::empty(a)); return 0; }
