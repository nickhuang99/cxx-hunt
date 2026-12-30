#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::year>{}(std::chrono::year{2026});
}
