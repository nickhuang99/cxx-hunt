#include <stdatomic.h>
#include <cstdio>
int main(){
  atomic_int a = 1;
  atomic_fetch_add(&a, 2);
  std::printf("%d\n", atomic_load(&a));
  return 0;
}
