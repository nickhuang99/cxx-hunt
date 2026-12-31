#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::chrono::year y = 2024y + years{2};
  std::printf("%d\n", (int)y); }
