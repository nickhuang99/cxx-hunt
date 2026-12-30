#include <variant>
#include <cstdio>
#include <string>
int main(){
  std::variant<int, std::string, double> v = 2.5;
  auto r = v.visit([](auto&& x) -> int { return (int)sizeof(x); });
  std::printf("r=%d\n", r);
  std::variant<int,double> v2 = 7;
  std::printf("r2=%d\n", v2.visit([](auto x){ return (int)sizeof(x); }));
}
