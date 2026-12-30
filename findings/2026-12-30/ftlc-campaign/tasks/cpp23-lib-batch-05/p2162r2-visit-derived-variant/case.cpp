// P2162R2 (LWG 3052): std::visit works for classes publicly derived from std::variant
#include <variant>
#include <string>
#include <cstdio>
#include <type_traits>
struct D : std::variant<int, std::string> { using std::variant<int, std::string>::variant; };
int main(){
  D a = 5, b = std::string("hi");
  int s = std::visit([](auto const& x, auto const& y){
    return (std::is_same_v<std::decay_t<decltype(x)>, int> ? 100 : 200)
         + (std::is_same_v<std::decay_t<decltype(y)>, int> ? 1 : 2);
  }, a, b);
  const char* r = std::visit([](auto const& x){
    return std::is_same_v<std::decay_t<decltype(x)>, int> ? "int" : "str";
  }, a);
  printf("s=%d r=%s\n", s, r);
}
