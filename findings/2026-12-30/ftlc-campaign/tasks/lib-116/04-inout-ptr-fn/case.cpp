#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(9); }
int main(){ std::unique_ptr<int> u = std::make_unique<int>(1);
  { auto ip = std::inout_ptr(u); reset(static_cast<int**>(ip)); }
  std::printf("%d\n", u ? *u : -1); }
