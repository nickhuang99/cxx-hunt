// supplementary probe (not the feature itself): &std::string::append static_cast to member pointer
#include <string>
#include <cstdio>
int main(){
  using S = std::string;
  using ASig = S& (S::*)(const char*);
  ASig ap = static_cast<ASig>(&S::append);
  S s; (s.*ap)("hi");
  std::printf("s=[%s]\n", s.c_str());
  return 0;
}
