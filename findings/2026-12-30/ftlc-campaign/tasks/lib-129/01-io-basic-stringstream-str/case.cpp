#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::stringstream ss; ss << "abc" << 7;
  std::string s = ss.str();
  std::stringstream t; t.str("xy");
  std::printf("%s %s %zu\n", s.c_str(), t.str().c_str(), t.str().size()); }
