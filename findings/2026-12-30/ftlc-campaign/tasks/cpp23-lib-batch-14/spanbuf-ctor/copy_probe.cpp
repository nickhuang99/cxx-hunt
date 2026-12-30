#include <spanstream>
#include <span>
#include <cstdio>
// probe: copy construction of basic_spanbuf is deleted by [spanbuf.ctor]/4
// gcc/clang: error (uses deleted function); ftlc 0.5.5: compiles and runs
int main(){
  char buf[8] = "abcd";
  std::spanbuf a{std::span<char>(buf, 8), std::ios_base::out};
  a.sputn("xy", 2);
  std::spanbuf b = a;          // ftlc: accepted; gcc/clang: error
  b.sputn("Z", 1);
  std::printf("a:%zu b:%zu buf=%.8s same_ptr=%d\n", a.span().size(), b.span().size(), buf,
              (int)(a.span().data() == b.span().data()));
  return 0;
}
