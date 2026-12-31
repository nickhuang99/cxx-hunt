#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)(weekday{1}==weekday{2}), (int)(weekday{3}==weekday{3}), (int)(weekday{1}!=weekday{2})); }
