#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::weekday_last>{}(std::chrono::weekday_last{std::chrono::weekday{1}});
}
