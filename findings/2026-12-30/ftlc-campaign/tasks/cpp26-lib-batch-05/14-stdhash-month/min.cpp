#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::month>{}(std::chrono::month{1});
}
