// utility/tuple/tuple cat — std::tuple_cat (C++11 [tuple.creation])
#include <tuple>
#include <string>
#include <cstdio>
int main(){
  auto a=std::make_tuple(1,2.5); auto b=std::make_tuple(std::string("x"));
  auto c=std::tuple_cat(a,b,std::make_tuple('z'));
  std::printf("sz=%zu %d %g %s %c\n", std::tuple_size<decltype(c)>::value, std::get<0>(c), std::get<1>(c), std::get<2>(c).c_str(), std::get<3>(c));
  std::tuple<> e1, e2; auto e=std::tuple_cat(e1,e2); std::printf("empty=%zu\n", std::tuple_size<decltype(e)>::value);
  auto one=std::tuple_cat(std::make_tuple(4)); static_assert(std::tuple_size<decltype(one)>::value==1, "size");
  std::printf("one=%d\n", std::get<0>(one));
  return 0;
}
