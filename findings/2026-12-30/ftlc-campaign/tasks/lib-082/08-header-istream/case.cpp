// header/istream — <istream>: operator>> for int/string/char, getline, putback/unget, ws (C++11)
#include <istream>
#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::istringstream is("42 3.5 word\nline two");
  int i; double d; std::string w;
  is >> i >> d >> w;
  is >> std::ws;
  std::string rest; std::getline(is, rest);
  std::printf("i=%d d=%g w=%s rest=%s\n", i, d, w.c_str(), rest.c_str());
  std::istringstream p("ab"); char c=p.get(); p.unget(); p.putback('x'); char y=p.get();
  std::printf("u=%c %c\n", c, y);
  return 0;
}
