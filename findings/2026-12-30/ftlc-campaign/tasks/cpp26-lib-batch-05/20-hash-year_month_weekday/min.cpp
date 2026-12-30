#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::year_month_weekday>{}(std::chrono::year_month_weekday{std::chrono::year{2026}, std::chrono::month{1}, std::chrono::weekday_indexed{std::chrono::weekday{1}, 1}});
}
