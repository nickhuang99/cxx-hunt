#include <spanstream>
#include <span>
#include <cstdio>
// probe: copy assignment of basic_spanbuf is deleted by [spanbuf.ctor]
// gcc/clang: error (uses deleted function); ftlc 0.5.5: compiles and runs
int main(){
  char ba[8] = "abcd", bb[8] = "efgh";
  std::spanbuf a{std::span<char>(ba, 8), std::ios_base::out};
  std::spanbuf c{std::span<char>(bb, 8), std::ios_base::out};
  a.sputn("xy", 2);
  c = a;                       // ftlc: accepted; gcc/clang: error
  c.sputn("Z", 1);
  std::printf("a:%zu c:%zu ba=%.8s bb=%.8s same_ptr=%d\n", a.span().size(), c.span().size(), ba, bb,
              (int)(a.span().data() == c.span().data()));
  return 0;
}
