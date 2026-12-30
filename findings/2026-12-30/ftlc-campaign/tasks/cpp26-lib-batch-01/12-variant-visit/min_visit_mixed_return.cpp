#include <variant>
#include <type_traits>
int main(){
  std::variant<int, double> v = 1;
  return (int)v.visit([](auto x){
    if constexpr (std::is_same_v<decltype(x), int>) return 1;
    else return 2.0;
  });
}
