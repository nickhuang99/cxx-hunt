#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::weekday>{}(std::chrono::weekday{1});
}
