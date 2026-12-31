#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(3); }
int main(){ std::unique_ptr<int> u = std::make_unique<int>(2);
  { std::inout_ptr_t<std::unique_ptr<int>, int*> ip(u); reset(static_cast<int**>(ip)); }
  std::printf("%d\n", u ? *u : -1); }
