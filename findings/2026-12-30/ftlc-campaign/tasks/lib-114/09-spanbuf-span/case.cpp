#include <spanstream>
#include <cstdio>
#include <span>
int main(){ std::span<char> sp; char buf[8]{};
  std::spanbuf a; std::spanbuf b(std::span<char>(buf)); char buf2[8]{}; std::spanbuf c(std::span<char>(buf2), std::ios_base::out);
  std::printf("%zu %zu %zu\n", a.span().size(), b.span().size(), c.span().size()); }
