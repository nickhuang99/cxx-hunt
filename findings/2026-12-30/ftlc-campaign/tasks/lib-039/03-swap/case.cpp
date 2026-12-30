// std::swap (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/swap.html
#include <utility>
#include <vector>
#include <cstdio>
int main(){ int a=1,b=2; std::swap(a,b); std::vector<int> v{1,2,3}, w{9};
  std::swap(v,w); int arr[2]={4,5}, arr2[2]={6,7}; std::swap(arr,arr2);
  printf("%d %d %zu %d %d %d\n", a, b, v.size(), w[0], arr[0], arr2[1]); return 0; }
