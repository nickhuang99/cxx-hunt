// utility/tuple/swap2 — std::swap(std::tuple) (C++11 [tuple.special])
#include <tuple>
#include <string>
#include <cstdio>
#include <utility>
int main(){
  auto a=std::make_tuple(1, std::string("a")); auto b=std::make_tuple(2, std::string("b"));
  std::swap(a,b);
  std::printf("a=%d,%s b=%d,%s\n", std::get<0>(a), std::get<1>(a).c_str(), std::get<0>(b), std::get<1>(b).c_str());
  using std::swap; swap(a,b);
  std::printf("back=%d\n", std::get<0>(a));
  auto c=std::make_tuple(1); std::swap(c,c); std::printf("self=%d\n", std::get<0>(c));
  return 0;
}
