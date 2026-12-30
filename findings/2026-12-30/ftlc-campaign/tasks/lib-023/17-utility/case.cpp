#include <utility>
#include <cstdio>
#include <tuple>
#include <type_traits>
#include <string>
struct S { int a; std::string b; };
int main(){
  int x = 1, y = 2;
  auto pr = std::make_pair(x, std::string("s"));
  auto t3 = std::make_tuple(1, 2.5, 'c');
  std::printf("pair=%d %s tuple=%d %.1f %c\n", pr.first, pr.second.c_str(), std::get<0>(t3), std::get<1>(t3), std::get<2>(t3));
  auto [a, b] = std::pair<int,int>(3, 4);
  auto [c, d, e] = t3;
  std::printf("sbd=%d %d %d %c\n", a, b, c, e);
  auto ex = std::exchange(x, 10);
  std::printf("exch=%d now=%d\n", ex, x);
  std::printf("as_const=%d\n", (int)std::is_const_v<std::remove_reference_t<decltype(std::as_const(x))>>);
  std::printf("inplace=%d\n", (int)std::is_same_v<decltype(std::in_place_index<1>), std::in_place_index_t<1>>);
  std::printf("tuple_cat=%d %d\n", std::get<0>(std::tuple_cat(std::make_tuple(1), std::make_tuple(2))), std::get<1>(std::tuple_cat(std::make_tuple(1), std::make_tuple(2))));
  std::printf("sc=%zu\n", std::tuple_size<decltype(t3)>::value);
  std::printf("elem=%d\n", (int)std::is_same_v<std::tuple_element_t<1, decltype(t3)>, double>);
  std::printf("pair_eq=%d\n", (int)(std::pair(1,2) == std::pair(1,2)));
  std::pair<int,int> p1{1,2}, p2{3,4};
  p1.swap(p2); std::printf("pswap=%d %d\n", p1.first, p2.second);
  std::printf("rel=%d\n", (int)(std::tuple(1,2) < std::tuple(1,3)));
  std::printf("unreach=%d\n", 1);
  void (*fn)() = nullptr; (void)fn;
  std::ignore = 42;
  std::printf("ignore=%d\n", 1);
}
