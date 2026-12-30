#include <functional>
#include <cstdio>
int main(){ std::ranges::less lt;
  printf("%d %d %d\n", (int)lt(1, 2), (int)lt(2, 1), (int)lt(1, 1)); }
