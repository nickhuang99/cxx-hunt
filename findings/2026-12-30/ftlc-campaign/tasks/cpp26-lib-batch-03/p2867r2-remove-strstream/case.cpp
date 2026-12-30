#include <sstream>
#include <cstdio>
// P2867R2: removing deprecated strstream — positive case: <sstream> replacement facilities still work
int main() {
  std::istringstream s("hi");
  char b[8]{};
  s.get(b, 8);
  std::ostringstream o;
  o << b << 42;
  printf("%s %zu\n", o.str().c_str(), o.str().size());
  return 0;
}
