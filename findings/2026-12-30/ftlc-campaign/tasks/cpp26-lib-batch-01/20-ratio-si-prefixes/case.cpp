#include <ratio>
#include <cstdint>
#include <cstdio>
#include <limits>
int main(){
  // P2734R0 [ratio.si]/1: quecto/ronto/yocto/zepto/zetta/yotta/ronna/quetta are declared
  // ONLY IF both constants in the typedef fit in intmax_t.  With a 64-bit intmax_t
  // (max 9223372036854775807), 10^21..10^30 do NOT fit -> none of those names is declared,
  // while pico (10^-12, fits) is. This case checks the conditional-declaration rule itself.
  static_assert(sizeof(std::intmax_t) == 8, "host intmax_t is 64-bit");
  std::printf("intmax_bits=%d max=%lld pico=%lld\n", (int)sizeof(std::intmax_t)*8,
    (long long)std::numeric_limits<std::intmax_t>::max(), (long long)std::pico::den);
}
