// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <new>
#include <cstdio>
#include <cstdlib>
static int calls = 0;
void* operator new(std::size_t n){ ++calls; return std::malloc(n ? n : 1); }
void operator delete(void* p) noexcept { std::free(p); }
#include <vector>
int main(){
  void* a = ::operator new(32); ::operator delete(a);
  std::vector<int> v(16, 1);
  printf("calls=%d v=%zu\n", calls, v.size()); }
