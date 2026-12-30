#include <concepts>
#include <cstdio>
struct Eq { bool operator()(int a, int b) const { return a == b; } };
struct Lt { bool operator()(int a, int b) const { return a < b; } };
int main(){
  printf("%d %d %d\n", (int)std::equivalence_relation<Eq, int, int>,
         (int)std::equivalence_relation<Lt, int, int>,
         (int)std::equivalence_relation<int, int, int>);
}
