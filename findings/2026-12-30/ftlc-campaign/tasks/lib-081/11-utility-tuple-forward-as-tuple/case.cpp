// utility/tuple/forward as tuple — std::forward_as_tuple (C++11 [tuple.creation])
#include <tuple>
#include <cstdio>
#include <type_traits>
static void f(std::tuple<int&, const int&> t){ std::get<0>(t)=7; std::printf("f=%d %d\n", std::get<0>(t), std::get<1>(t)); }
int main(){
  int a=1; const int b=2;
  auto t=std::forward_as_tuple(a,b);
  std::printf("types=%d %d\n", (int)std::is_same<decltype(std::get<0>(t)),int&>::value, (int)std::is_same<decltype(std::get<1>(t)),const int&>::value);
  f(std::forward_as_tuple(a,b));
  std::printf("a=%d\n", a);
  return 0;
}
