#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1), p2 = std::make_shared<int>(2);
  std::printf("%d %d\n", (int)(p1.owner_before(p2) || p2.owner_before(p1)), (int)p1.owner_before(p1)); }
