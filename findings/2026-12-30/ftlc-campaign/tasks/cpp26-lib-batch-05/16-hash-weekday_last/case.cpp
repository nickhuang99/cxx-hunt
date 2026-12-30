#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  std::hash<std::chrono::weekday_last> h;
  auto v1 = weekday_last{weekday{5}}; auto v2 = weekday_last{weekday{5}}; auto v3 = weekday_last{weekday{2}};
  std::printf("eq=%d noexcept=%d\n", (int)(h(v1)==h(v2)), (int)noexcept(h(v1)));
  (void)v3;
  std::printf("ok=%d\n", (int)v1.ok());
}
