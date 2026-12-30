// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <cstdio>
#include <unordered_set>
int main(){ std::chrono::year_month_day_last d{std::chrono::year{2024}, std::chrono::month_day_last{std::chrono::month{2}}};
  std::hash<std::chrono::year_month_day_last> h;
  auto a = h(d), b = h(d);
  std::unordered_set<std::chrono::year_month_day_last, std::hash<std::chrono::year_month_day_last>> s;
  s.insert(d); s.insert(d);
  printf("%d %zu\n", (int)(a == b), s.size()); }
