#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::day>{}(std::chrono::day{1});
}
