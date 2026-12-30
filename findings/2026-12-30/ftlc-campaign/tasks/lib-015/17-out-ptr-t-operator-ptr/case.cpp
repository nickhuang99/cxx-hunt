#include <memory>
#include <cstdio>
int main(){
  std::unique_ptr<int> u;
  std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
  int** pp = static_cast<int**>(op);
  void** vp = static_cast<void**>(op);
  printf("%d %d\n", (int)(pp != nullptr), (int)(vp != nullptr));
}
