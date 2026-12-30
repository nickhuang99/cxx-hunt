#include <memory>
#include <cstdio>
#include <type_traits>
int main(){
  std::unique_ptr<int> a(new int(5));
  { auto t = std::inout_ptr(a);
    int** pa = static_cast<int**>(t);
    delete *pa; *pa = new int(8); }
  std::unique_ptr<int> b(new int(1));
  { auto t = std::inout_ptr(b);
    void** vb = static_cast<void**>(t);
    delete static_cast<int*>(*vb); *vb = new int(11); }
  printf("%d %d\n", *a, *b);
  int* raw = new int(3);
  { auto t = std::inout_ptr(raw);
    int** p = static_cast<int**>(t);
    delete *p; *p = new int(4); }
  printf("%d\n", *raw);
  delete raw;
}
