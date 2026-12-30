#include <strstream>
#include <cstdio>
// P2867R2 negative probe: <strstream> / std::istrstream are removed in C++26 (must be ill-formed)
int main() {
  std::istrstream s("hi");
  char b[8]{};
  s.get(b, 8);
  printf("%s\n", b);
  return 0;
}
