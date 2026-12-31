#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream o; std::string s = "x";
  o << "a" << 1; std::string r = o.str();
  std::ostringstream o2; o2 << std::move(s); std::printf("%s|%s\n", r.c_str(), o2.str().c_str()); }
