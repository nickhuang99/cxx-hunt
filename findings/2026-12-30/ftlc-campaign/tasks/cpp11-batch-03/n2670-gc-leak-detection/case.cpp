#include <memory>
#include <cstdio>
int main(){
  std::pointer_safety s = std::get_pointer_safety();
  printf("ps=%d\n", (int)s);
  int x = 5;
  std::declare_reachable(&x);
  int *p = std::undeclare_reachable(&x);
  (void)p;
  std::declare_no_pointers((char*)&x, sizeof x);
  std::undeclare_no_pointers((char*)&x, sizeof x);
  std::pointer_safety s2 = std::get_pointer_safety();
  printf("ps2=%d\n", (int)s2);
  return 0;
}
