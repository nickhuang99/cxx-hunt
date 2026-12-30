// C++ named requirement: ContiguousContainer (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/ContiguousContainer.html
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; std::string s("abc");
  printf("%d %d\n", (int)(v.end() - v.begin()), (int)(*(s.data()+1))); return 0; }
