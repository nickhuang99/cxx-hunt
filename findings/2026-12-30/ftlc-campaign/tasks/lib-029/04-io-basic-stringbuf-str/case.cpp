#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb; std::ostream os{&sb}; os << "num=" << 7;
  auto s = sb.str(); sb.str(s + "!");
  std::printf("s1=[%s] s2=[%s]\n", s.c_str(), sb.str().c_str()); }
