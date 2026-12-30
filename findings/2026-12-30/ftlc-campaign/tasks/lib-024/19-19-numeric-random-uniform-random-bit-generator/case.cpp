#include <concepts>
#include <random>
#include <cstdio>
struct G {
  using result_type = unsigned;
  static constexpr result_type min() { return 0; }
  static constexpr result_type max() { return 99; }
  result_type operator()() { s = (s * 7u + 1u) % 100u; return s; }
  static unsigned s;
};
unsigned G::s = 3;
struct Bad { using result_type = unsigned;
  static constexpr result_type min() { return 5; } static constexpr result_type max() { return 1; }
  result_type operator()() { return 0; } };
int main(){
  printf("%d %d %d %d\n", (int)std::uniform_random_bit_generator<G>,
         (int)std::uniform_random_bit_generator<std::mt19937>,
         (int)std::uniform_random_bit_generator<int>,
         (int)std::uniform_random_bit_generator<Bad>);
}
