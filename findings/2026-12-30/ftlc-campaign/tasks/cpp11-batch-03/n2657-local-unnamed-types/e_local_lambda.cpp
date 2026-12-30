#include <cstdio>
template<class T> int f(T){ return sizeof(T) > 0 ? 1 : 0; }
struct L2 { int x; };
int main(){
  struct L { int x; };
  enum E { A, B };
  printf("%d %d %d\n", f(L{1}), f(A), f([](){ return 1; }));
  return 0;
}
