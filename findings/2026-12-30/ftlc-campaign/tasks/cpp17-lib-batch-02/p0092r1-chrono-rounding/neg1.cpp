// Negative: floor/ceil/round take ONE duration argument
#include <chrono>
int main(){
  auto x = std::chrono::floor<std::chrono::seconds>(std::chrono::milliseconds(1), std::chrono::milliseconds(2));
  (void)x;
}
