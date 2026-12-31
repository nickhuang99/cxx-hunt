#include <variant>
int main(){
  std::variant<int,double> v = 1;
  int a = v.visit([](auto x){ return (int)x; });          // variant::visit member: C++26 P2637R3
  int b = std::visit<int>([](auto x){ return (int)x; }, v); // std::visit<R>: C++20 P0655R1
  return a + b;
}
