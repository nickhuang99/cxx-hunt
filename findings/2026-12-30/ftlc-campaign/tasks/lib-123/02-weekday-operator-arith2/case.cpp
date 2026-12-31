#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday w = Friday + days{3}; weekday v = w - days{7};
  std::printf("%u %u\n", (unsigned)w.c_encoding(), (unsigned)v.c_encoding()); }
