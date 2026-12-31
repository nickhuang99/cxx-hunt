#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)(2023y < 2024y), (int)(2024y == 2024y), (int)((2025y <=> 2024y) > 0)); }
