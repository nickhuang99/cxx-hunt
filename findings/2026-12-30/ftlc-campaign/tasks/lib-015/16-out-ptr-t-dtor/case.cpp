#include <memory>
#include <cstdio>
int main(){
  std::unique_ptr<int> u(new int(1));
  {
    std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
    *op.operator int**() = new int(2);
  }
  printf("%d\n", *u);
}
