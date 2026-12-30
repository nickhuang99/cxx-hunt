// P2075R6 std::philox_engine — counter-based random number engine (C++26)
// why: parallelizable counter-based PRNG; result_type/word_size/word_count/round_count + multipliers/round_consts
#include <random>
#include <type_traits>
#include <cstdio>
int main() {
  using E = std::philox_engine<std::uint_fast32_t, 32, 4, 10,
                               0xCD9E8D57, 0x9E3779B9, 0xD2511F53, 0xBB67AE85>;
  static_assert(E::word_size == 32 && E::word_count == 4 && E::round_count == 10);
  static_assert(std::is_same_v<E::result_type, std::uint_fast32_t>);
  std::philox4x32 e(42), e2(42);
  auto a = e();
  auto b = e2();
  e.discard(2);
  auto c = e();
  std::printf("%u %u %u %d %u %u\n", (unsigned)a, (unsigned)b, (unsigned)c,
              (int)(a == b), (unsigned)E::min(), (unsigned)E::max());
}
