// constraint: abs does not participate unless numeric_limits<Rep>::is_signed ([time.duration.alg])
// expected under -std=c++17: REJECTED (no matching function)
#include <chrono>
#include <cstdio>
int main() {
  std::chrono::duration<unsigned> d(1u);
  auto r = std::chrono::abs(d);
  printf("abs_unsigned=%u\n", r.count());
  return 0;
}
