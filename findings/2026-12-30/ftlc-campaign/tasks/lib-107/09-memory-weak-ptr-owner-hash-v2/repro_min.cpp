#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1); std::weak_ptr<int> w1 = p1, w2 = p1;
  std::printf("%d\n", (int)(w1.owner_hash() == w2.owner_hash())); }
