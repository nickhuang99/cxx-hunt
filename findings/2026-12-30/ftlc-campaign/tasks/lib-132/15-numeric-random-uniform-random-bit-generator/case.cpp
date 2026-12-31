#include <random>
#include <cstdio>
int main(){
  std::uniform_random_bit_generator auto g = std::mt19937(2);
  (void)g;
  static_assert(std::uniform_random_bit_generator<std::mt19937>);
  std::printf("%d\n", 1);
  return 0;
}
