#include <sstream>
#include <cstdio>
int main(){
  std::ostringstream os;
  os << std::unitbuf << 1 << 2 << std::nounitbuf;
  std::printf("%s\n", os.str().c_str());
  return 0;
}
