#include <ratio>
#include <cstdio>
int main(){ using R = std::ratio_add<std::ratio<1,2>, std::ratio<1,3>>; std::printf("%lld/%lld\n", (long long)R::num, (long long)R::den); }
