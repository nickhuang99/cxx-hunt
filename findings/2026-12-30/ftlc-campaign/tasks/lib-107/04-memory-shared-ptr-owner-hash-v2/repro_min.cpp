#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1), p2 = p1;
  std::printf("%d\n", (int)(p1.owner_hash() == p2.owner_hash())); }
