#include <ranges>
#include <vector>
#include <tuple>
#include <cstdio>
int main(){
  using R = std::ranges::subrange<std::vector<int>::iterator, std::vector<int>::iterator>;
  std::printf("ts=%d\n", (int)std::tuple_size_v<R>);
}
