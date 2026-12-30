#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> u;
  std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
  printf("ok %d\n", (int)(op.operator int**() != nullptr)); }
