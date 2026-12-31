#include <streambuf>
#include <cstdio>
struct B : std::streambuf {
  char b[8] = {};
  B(){ setp(b, b + 8); }
  int n() const { return (int)(pptr() - pbase()); }
};
int main(){ B b; b.sputc('x'); b.sputc('y'); std::printf("%d %c%c\n", b.n(), b.b[0], b.b[1]); }
