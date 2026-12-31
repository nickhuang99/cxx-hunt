#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(11); }
int main(){ std::unique_ptr<int> u; {
    auto ip = std::inout_ptr(u);
    reset(static_cast<int**>(ip)); 
  }
  std::printf("%d\n", u ? *u : -1); }
