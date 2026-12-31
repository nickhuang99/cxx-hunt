#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(1);
  std::uniform_int_distribution<int> d(1, 6);
  std::printf("%d\n", d(g));
  return 0;
}
