// P2013R5: freestanding implementations get optional ::operator new (replaceable).
// Hosted case: a replaceable global operator new overload is usable.
#include <cstdio>
#include <cstdlib>
static int allocs = 0;
void* operator new(std::size_t n){ ++allocs; return std::malloc(n); }
void operator delete(void* p) noexcept { std::free(p); }
int main(){
  int* p = new int(7);
  printf("%d %d\n", *p, allocs);
  delete p;
}
