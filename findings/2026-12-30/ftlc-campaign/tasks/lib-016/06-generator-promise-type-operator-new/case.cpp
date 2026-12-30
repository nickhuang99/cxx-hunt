#include <generator>
#include <coroutine>
#include <new>
#include <cstdio>
static std::generator<int> gen(){ co_yield 1; co_yield 2; }
int main(){
  int s = 0;
  for (int v : gen()) s += v;
  printf("%d\n", s);
  using P = std::generator<int>::promise_type;
  void* p = P::operator new(64);
  printf("%d\n", (int)(p != nullptr));
  P::operator delete(p, 64);
}
