#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{7,8,9};
  std::ranges::subrange sr(v.begin(), v.end());
  std::printf("%d %d %d\n", *std::get<0>(sr), *std::get<1>(sr), *std::ranges::next(std::get<0>(sr)));
}
