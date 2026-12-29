#include <cstdio>
struct Base { int v=1; };
struct D : Base {
  int get(this const D& self) { return self.v + 1; }
  template <class Self> int get2(this Self&& self) { return self.v + 2; }
};
int main(){ D d; const D& cd = d; std::printf("%d %d %d\n", d.get(), cd.get(), d.get2()); return 0; }
