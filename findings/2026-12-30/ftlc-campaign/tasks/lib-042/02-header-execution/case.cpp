// header <execution> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/execution.html
#include <execution>
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2}; std::sort(std::execution::seq, v.begin(), v.end());
  printf("%d %d\n", v[0], (int)std::is_execution_policy_v<decltype(std::execution::seq)>); return 0; }
