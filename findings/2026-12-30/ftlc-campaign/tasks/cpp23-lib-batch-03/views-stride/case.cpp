// P1899R3 views::stride
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  auto r = std::views::iota(0,10) | std::views::stride(3);
  for(int x: r) printf("%d ", x); printf("\n");
  std::vector<int> v{0,1,2,3,4,5};
  auto s = v | std::views::drop(1) | std::views::stride(2);
  for(int x: s) printf("%d ", x); printf("\n");
  printf("sz=%zu\n", (size_t)std::ranges::distance(std::views::iota(0,10) | std::views::stride(4)));
  return 0;
}
