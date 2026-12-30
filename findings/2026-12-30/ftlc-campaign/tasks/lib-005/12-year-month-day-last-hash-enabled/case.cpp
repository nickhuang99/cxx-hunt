#include <chrono>
#include <cstdio>
int main(){ using T = std::chrono::year_month_day_last;
  printf("enabled=%d\n", (int)std::is_default_constructible_v<std::hash<T>>);
  std::unordered_multiset<T, std::hash<T>> s; s.insert(T{std::chrono::year{2023}, std::chrono::month_day_last{std::chrono::month{1}}});
  printf("n=%zu\n", s.size()); }
