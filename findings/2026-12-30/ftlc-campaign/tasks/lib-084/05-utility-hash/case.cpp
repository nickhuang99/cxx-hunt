// utility/hash — std::hash primary template + specializations int/string/pointer/float (C++11 [hash])
#include <functional>
#include <string>
#include <cstdio>
int main(){
  std::hash<int> hi; std::hash<std::string> hs; std::hash<double> hd; std::hash<const char*> hp;
  std::printf("int_det=%d str_det=%d\n", hi(42)==hi(42), hs(std::string("abc"))==hs(std::string("abc")));
  std::printf("double=%d ptr=%d\n", hd(1.5)==hd(1.5), hp("x")==hp("x"));
  std::printf("int_range=%d\n", (int)(hi(0)!=hi(1) || hi(1)!=hi(2)));
  return 0;
}
