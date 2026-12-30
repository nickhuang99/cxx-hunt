#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::month_day>{}(std::chrono::month_day{std::chrono::month{1}/std::chrono::day{1}});
}
