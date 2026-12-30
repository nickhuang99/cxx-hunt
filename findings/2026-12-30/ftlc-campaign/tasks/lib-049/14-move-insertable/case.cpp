// C++ named requirement: MoveInsertable (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/MoveInsertable.html
#include <vector>
#include <memory>
#include <cstdio>
int main(){ std::vector<std::unique_ptr<int>> v; v.push_back(std::unique_ptr<int>(new int(3)));
  printf("%d\n", *v[0]); return 0; }
