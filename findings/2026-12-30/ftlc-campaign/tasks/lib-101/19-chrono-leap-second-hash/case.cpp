#include <chrono>
#include <cstdio>
#include <vector>
int main(){ using namespace std::chrono;
  std::hash<leap_second> h;
  const auto &t = leap_seconds();
  auto a = h(t[0]);
  printf("%d %zu\n", (int)(a == h(t[0])), t.size() > 0 ? 1u : 0u); }
