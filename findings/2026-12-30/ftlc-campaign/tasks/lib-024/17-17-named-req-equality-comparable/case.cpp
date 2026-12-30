#include <concepts>
#include <cstdio>
struct S { int v; friend bool operator==(S a, S b) { return a.v == b.v; } };
struct N { int v; };
int main(){
  printf("%d %d %d\n", (int)std::equality_comparable<S>, (int)std::equality_comparable<int>,
         (int)std::equality_comparable<N>);
}
