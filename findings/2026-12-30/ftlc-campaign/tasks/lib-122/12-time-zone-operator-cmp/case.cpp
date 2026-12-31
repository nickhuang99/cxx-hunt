#include <chrono>
#include <cstdio>
int main(){ const std::chrono::time_zone* z = std::chrono::locate_zone("UTC");
  std::printf("%d %d\n", (int)(z != nullptr), (int)(*z == *z)); }
