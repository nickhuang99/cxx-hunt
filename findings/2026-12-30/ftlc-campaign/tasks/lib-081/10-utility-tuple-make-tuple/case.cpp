// utility/tuple/make tuple — std::make_tuple (C++11 [tuple.creation])
#include <tuple>
#include <string>
#include <cstdio>
int main(){
  auto t=std::make_tuple(1, 'a', 2.5, std::string("s"));
  std::printf("sz=%zu %d %c %g %s\n", std::tuple_size<decltype(t)>::value, std::get<0>(t), std::get<1>(t), std::get<2>(t), std::get<3>(t).c_str());
  auto r=std::make_tuple(); std::printf("empty_sz=%zu\n", std::tuple_size<decltype(r)>::value);
  int x=5; auto tr=std::make_tuple(x); std::get<0>(tr)=9;
  std::printf("copy=%d %d\n", x, std::get<0>(tr));
  return 0;
}
