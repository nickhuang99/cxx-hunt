#include <new>
#include <cstdio>
int main(){ void* p = ::operator new(sizeof(int));
  ::operator delete(p);
  std::align_val_t a = static_cast<std::align_val_t>(16);
  printf("%zu\n", (size_t)a); }
