#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<leap_second, std::hash<leap_second>> s;
  for (const auto &ls : leap_seconds()) s.insert(ls);
  printf("n=%zu\n", s.size()); }
