#include <chrono>
#include <functional>
int main(){
  std::hash<std::chrono::year_month>{}(std::chrono::year{2026}/std::chrono::month{1});
}
