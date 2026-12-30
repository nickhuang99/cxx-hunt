#include <functional>
#include <cstdio>
int main(){ std::ranges::equal_to eq;
  printf("%d %d %d\n", (int)eq(1, 1), (int)eq(1, 2), (int)std::is_same_v<std::ranges::equal_to, std::equal_to<>>); }
