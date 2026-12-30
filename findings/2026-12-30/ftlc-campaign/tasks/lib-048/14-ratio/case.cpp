// Compile-time rational arithmetic (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/ratio.html
#include <ratio>
#include <cstdio>
int main(){ using R = std::ratio_add<std::ratio<1,3>, std::ratio<1,6>>::type;
  printf("%ld %ld\n", (long)R::num, (long)R::den); return 0; }
