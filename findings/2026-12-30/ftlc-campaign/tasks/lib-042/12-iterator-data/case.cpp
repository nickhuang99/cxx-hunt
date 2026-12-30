// std::data (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/data.html
#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{4,5,6}; int a[3]={7,8,9};
  printf("%d %d\n", *std::data(v), *std::data(a)); return 0; }
