#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::stringbuf sb;
  sb.sputn("xyz", 3);
  std::printf("%s %zu\n", sb.str().c_str(), sb.str().size());
  return 0;
}
