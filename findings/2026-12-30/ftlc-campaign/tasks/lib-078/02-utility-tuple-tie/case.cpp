// utility/tuple/tie — std::tie / std::ignore (C++11 [tuple.creation])
#include <tuple>
#include <cstdio>
int main(){
  int a=0; double b=0; char c=0;
  auto t=std::tie(a,b,c);
  std::tie(a, std::ignore, c) = std::make_tuple(7, 8.5, 'z');
  std::printf("a=%d b=%g c=%c sz=%zu\n", a, b, c, std::tuple_size<decltype(t)>::value);
  return 0;
}
