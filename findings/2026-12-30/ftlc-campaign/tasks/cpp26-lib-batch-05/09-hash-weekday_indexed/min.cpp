#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::weekday_indexed>{}(std::chrono::weekday_indexed{std::chrono::weekday{1}, 1});
}
