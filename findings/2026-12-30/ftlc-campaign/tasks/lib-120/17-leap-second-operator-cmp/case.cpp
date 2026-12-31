#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  const auto& ls = get_tzdb().leap_seconds;
  if (ls.size() < 2) { std::printf("no-leap %zu\n", ls.size()); return 0; }
  leap_second a = ls[0], b = ls[0], c = ls[1];
  std::printf("%d %d %d %d\n", (int)(a == b), (int)(a != c), (int)(a < c), (int)((a <=> c) < 0)); }
