// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<year_month_weekday_last, std::hash<year_month_weekday_last>> s;
  year_month_weekday_last d{year{2024}, month{6}, weekday_last{weekday{4}}};
  s.insert(d); s.insert(d);
  printf("n=%zu\n", s.size()); }
