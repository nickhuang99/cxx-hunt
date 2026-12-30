// probe: duplicate types with in_place_index, generic-lambda visit
#include <variant>
#include <string>
#include <cstdio>
int main(){
  std::variant<int, int> dup(std::in_place_index<1>, 7);
  std::printf("%zu %d\n", dup.index(), std::get<1>(dup));
  std::variant<int, std::string> v = 3;
  std::visit([](auto& x){ (void)x; }, v);
  std::variant<int, int> w(std::in_place_index<0>, 4);
  auto r = std::visit([](int a, int b){ return a + b; }, std::variant<int,int>(std::in_place_index<0>, 3), w);
  std::printf("%zu %zu %d\n", v.index(), dup.index(), r);
  return 0;
}
