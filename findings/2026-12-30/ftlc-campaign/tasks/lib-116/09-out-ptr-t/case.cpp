#include <memory>
#include <cstdio>
void alloc(int** pp){ *pp = new int(21); }
int main(){ std::unique_ptr<int> u; {
    auto op = std::out_ptr(u); alloc(static_cast<int**>(op));
  }
  std::printf("%d\n", u ? *u : -1); }
