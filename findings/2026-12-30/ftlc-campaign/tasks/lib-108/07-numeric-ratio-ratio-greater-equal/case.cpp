#include <ratio>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::ratio_greater_equal<std::ratio<1,2>, std::ratio<1,3>>::value,
  (int)std::ratio_greater_equal_v<std::ratio<1,3>, std::ratio<1,2>>); }
