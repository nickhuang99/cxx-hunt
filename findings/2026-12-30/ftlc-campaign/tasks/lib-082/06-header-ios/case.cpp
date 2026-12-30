// header/ios — <ios>: ios_base flags/precision/width, boolalpha, fmtflags manipulators (C++11)
#include <ios>
#include <iomanip>
#include <sstream>
#include <cstdio>
int main(){
  std::ostringstream o;
  o << std::hex << 255 << "," << std::dec << 42 << "," << std::boolalpha << true;
  std::printf("s=%s\n", o.str().c_str());
  std::ostringstream p; p << std::fixed << std::setprecision(2) << 1.5;
  std::printf("p=%s\n", p.str().c_str());
  std::printf("fl=%d\n", (int)((std::ios_base::hex & std::ios_base::basefield)!=0));
  return 0;
}
