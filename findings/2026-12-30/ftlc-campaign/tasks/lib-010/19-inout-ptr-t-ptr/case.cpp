#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> u(new int(9));
  { std::inout_ptr_t<std::unique_ptr<int>&, int*> ip(u); (void)ip; }
  printf("ok %d\n", *u); }
