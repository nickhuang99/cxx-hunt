#include <functional>
#include <cstdio>
int add(int a, int b){ return a + b; }
bool pos(int a){ return a > 0; }
int main(){
  // P2714R1: callables as non-type template arguments
  auto f = std::bind_front<&add>(10);
  auto g = std::bind_back<&add>(10);
  auto n = std::not_fn<&pos>();
  printf("%d %d %d %d\n", f(5), g(5), (int)n(-1), (int)n(5));
}
