#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::ostringstream os;
  os << 42 << ' ' << "kg";
  std::printf("%s\n", os.str().c_str());
  return 0;
}
