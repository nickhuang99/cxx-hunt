#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  std::hash<std::chrono::month_day> h;
  auto v1 = month{12}/day{30}; auto v2 = month{12}/day{30}; auto v3 = month{2}/day{28};
  std::printf("eq=%d noexcept=%d\n", (int)(h(v1)==h(v2)), (int)noexcept(h(v1)));
  (void)v3;
  std::printf("ok=%d\n", (int)v1.ok());
}
