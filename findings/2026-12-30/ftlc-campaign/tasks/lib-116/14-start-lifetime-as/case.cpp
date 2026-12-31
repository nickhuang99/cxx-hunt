#include <memory>
#include <cstdio>
#include <cstddef>
struct X { int a; short b; };
int main(){ alignas(X) unsigned char buf[sizeof(X)]{};
  X* x = std::start_lifetime_as<X>(buf); x->a = 5; x->b = 2;
  int* arr = std::start_lifetime_as_array<int>(buf, 2);
  std::printf("%d %d %d\n", x->a, x->b, (int)(arr!=nullptr)); }
