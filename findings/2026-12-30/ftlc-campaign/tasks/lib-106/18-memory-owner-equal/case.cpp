#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1), p2 = p1; std::owner_equal eq;
  std::printf("%d %d\n", (int)eq(p1, p2), (int)eq(p1, std::make_shared<int>(1))); }
