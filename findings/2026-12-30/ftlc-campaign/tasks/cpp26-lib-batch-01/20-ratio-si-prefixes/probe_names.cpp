#include <ratio>
#include <cstdio>
int main(){
  // Would compile only if the host intmax_t were >= 128 bits.
  // On this 64-bit-intmax_t host all three must REJECT (name not declared, [ratio.si]/1).
  std::printf("%lld\n", (long long)std::quecto::num);
}
