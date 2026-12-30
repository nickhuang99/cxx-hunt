#include <memory>
#include <cstdio>
int main(){
  std::unique_ptr<int> u(new int(1));
  std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
  printf("%d %d\n", (int)(op.operator int**() != nullptr), (int)(u == nullptr));
}
