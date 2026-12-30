// io/basic stringstream/swap2 — std::swap(basic_stringstream) (C++11 [stringstream.cons]/C++11 DR)
#include <sstream>
#include <string>
#include <cstdio>
#include <utility>
int main(){
  std::stringstream a(std::string("x=1")), b(std::string("y=2"));
  std::swap(a,b);
  std::string s1=a.str(), s2=b.str();
  std::printf("after=%s %s\n", s1.c_str(), s2.c_str());
  std::string k; a>>k; int v=0; a>>v;
  std::printf("parse=%s %d\n", k.c_str(), v);
  using std::swap; swap(a,b);
  std::printf("back=%s\n", a.str().c_str());
  return 0;
}
