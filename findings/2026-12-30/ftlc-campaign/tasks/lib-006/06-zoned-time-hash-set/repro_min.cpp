// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<zoned_time<seconds>> s;
  zoned_time<seconds> z{"UTC", sys_time<seconds>{seconds{100}}};
  s.insert(z); s.insert(z);
  printf("n=%zu\n", s.size()); }
