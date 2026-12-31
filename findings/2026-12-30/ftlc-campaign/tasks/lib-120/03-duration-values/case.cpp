#include <chrono>
#include <cstdio>
int main(){ using T = std::chrono::duration_values<int>;
  std::printf("%d %d %d\n", T::zero(), T::max(), T::min()); }
