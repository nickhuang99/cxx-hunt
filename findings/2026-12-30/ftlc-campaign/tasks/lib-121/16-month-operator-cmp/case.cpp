#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)(month{1} < month{2}), (int)(month{3} == month{3}), (int)((month{5} <=> month{4}) > 0)); }
