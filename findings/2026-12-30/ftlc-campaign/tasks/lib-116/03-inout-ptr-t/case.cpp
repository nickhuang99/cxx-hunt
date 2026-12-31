#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(11); }
int main(){ std::unique_ptr<int> u = std::make_unique<int>(4);
  { auto ip = std::inout_ptr(u); reset(ip); }
  std::printf("%d\n", u ? *u : -1); }
