// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<month_day_last, std::hash<month_day_last>> s;
  s.insert(month_day_last{month{2}});
  s.insert(month_day_last{month{2}});
  s.insert(month_day_last{month{4}});
  printf("n=%zu\n", s.size()); }
