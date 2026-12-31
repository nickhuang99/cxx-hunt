#include <sstream>
#include <ios>
#include <cstdio>
int main(){
  std::ios a(nullptr);
  a.setstate(std::ios_base::eofbit);
  std::ios b(nullptr);
  b = std::move(a);
  std::printf("b_eof=%d b_good=%d\n", (int)b.eof(), (int)b.good());
}
