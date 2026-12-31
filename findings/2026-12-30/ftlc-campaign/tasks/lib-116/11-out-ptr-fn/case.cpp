#include <memory>
#include <cstdio>
void make(int** pp){ *pp = new int(44); }
int main(){ std::unique_ptr<int> u; { auto op = std::out_ptr(u, static_cast<int**>(nullptr)); (void)op; }
  std::printf("%d\n", u ? *u : 0); }
