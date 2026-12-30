#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  const auto &v = leap_seconds();
  printf("%d %d\n", (int)(v[0] == v[0]), (int)(v[0] < v[1])); }
