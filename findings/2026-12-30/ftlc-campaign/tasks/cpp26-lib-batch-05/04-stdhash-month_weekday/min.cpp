#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::month_weekday>{}(std::chrono::month_weekday{std::chrono::month{1}, std::chrono::weekday_indexed{std::chrono::weekday{1}, 1}});
}
