// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<month_weekday_last, std::hash<month_weekday_last>> s;
  s.insert(month_weekday_last{month{5}, weekday_last{weekday{2}}});
  s.insert(month_weekday_last{month{5}, weekday_last{weekday{2}}});
  printf("n=%zu\n", s.size()); }
