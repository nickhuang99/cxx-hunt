#include <memory>
#include <cstdio>
int main(){
  alignas(int) unsigned char buf[sizeof(int)];
  int* p = std::construct_at(reinterpret_cast<int*>(buf), 5);
  int v = *p;
  std::destroy_at(p);
  std::allocator<int> a;
  int* q = a.allocate(2);
  bool nn = q != nullptr;
  a.deallocate(q, 2);
  printf("%d %d %d\n", v, (int)nn, (int)(std::pointer_traits<int*>::pointer_to(v) == &v));
}
