#include <memory>
#include <cstdio>
void make(int** pp){ *pp = new int(33); }
int main(){ std::unique_ptr<int> u; { auto op = std::out_ptr(u); make(static_cast<int**>(op)); }
  std::printf("%d %d\n", u ? *u : -1, (int)(u!=nullptr)); }
