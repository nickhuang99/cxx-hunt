#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::ostringstream os;
  os << 'a' << "bc" << 12;
  std::string s = (std::ostringstream() << 1.5).str();
  printf("[%s] [%s] %d\n", os.str().c_str(), s.c_str(), (int)(s == "1.5")); }
