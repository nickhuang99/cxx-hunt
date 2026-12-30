// P2407R5: freestanding partial classes — <string_view>/<optional>/<variant>/<expected>/<span> partial
#include <string_view>
#include <optional>
#include <variant>
#include <cstdio>
int main(){
  std::string_view sv = "abc";
  std::optional<int> o = 5;
  std::variant<int, char> v = 'x';
  printf("%zu %d %c\n", sv.size(), *o, std::get<char>(v));
}
