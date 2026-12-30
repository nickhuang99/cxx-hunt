#include <concepts>
#include <cstdio>
struct P { bool operator()(int x) const { return x > 0; } };
struct Q { int operator()(int x) const { return x + 1; } };
int main(){
  printf("%d %d %d\n", (int)std::predicate<P, int>, (int)std::predicate<Q, int>,
         (int)std::predicate<void, int>);
}
