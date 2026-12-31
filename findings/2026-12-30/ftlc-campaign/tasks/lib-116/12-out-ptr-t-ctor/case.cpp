#include <memory>
#include <cstdio>
void make(int** pp){ *pp = new int(2); }
int main(){ std::unique_ptr<int> u;
  { std::out_ptr_t<std::unique_ptr<int>, int*> op(u); make(static_cast<int**>(op)); }
  std::printf("%d\n", u ? *u : 0); }
