#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  std::hash<std::chrono::day> h;
  auto v1 = day{15}; auto v2 = day{15}; auto v3 = day{31};
  std::printf("eq=%d noexcept=%d\n", (int)(h(v1)==h(v2)), (int)noexcept(h(v1)));
  (void)v3;
  std::printf("ok=%d\n", (int)v1.ok());
}
