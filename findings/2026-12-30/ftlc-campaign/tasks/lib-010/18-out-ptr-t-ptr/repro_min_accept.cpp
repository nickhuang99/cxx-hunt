#include <memory>
#include <cstdio>
int main(){ int* raw = nullptr;
  std::out_ptr_t<int*&, int*> op(raw);
  (void)op; printf("ok\n"); }
