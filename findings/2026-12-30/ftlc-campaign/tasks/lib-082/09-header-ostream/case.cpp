// header/ostream — <ostream>: operator<< for builtins/strings, put/flush/endl (C++11)
#include <ostream>
#include <sstream>
#include <cstdio>
int main(){
  std::ostringstream o;
  o << 1 << ' ' << 2.5 << ' ' << "s" << std::endl;
  o.put('!');
  std::string s=o.str();
  std::printf("out=%s len=%zu flush=%d\n", s.c_str(), s.size(), 1);
  return 0;
}
