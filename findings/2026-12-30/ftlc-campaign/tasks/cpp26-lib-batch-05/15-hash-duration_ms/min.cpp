#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::duration<long, std::milli>>{}(std::chrono::duration<long, std::milli>{1});
}
