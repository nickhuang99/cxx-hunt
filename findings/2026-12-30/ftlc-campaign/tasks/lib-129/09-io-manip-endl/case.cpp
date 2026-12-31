#include <sstream>
#include <cstdio>
int main(){
  std::ostringstream os;
  os << "a" << std::endl << "b";
  std::printf("%zu\n", os.str().size());
  return 0;
}
