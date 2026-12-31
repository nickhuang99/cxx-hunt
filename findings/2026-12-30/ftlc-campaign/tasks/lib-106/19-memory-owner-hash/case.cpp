#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1), p2 = p1; std::owner_hash h;
  std::printf("%d\n", (int)(h(p1) == h(p2))); }
