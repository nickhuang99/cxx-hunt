#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::spanbuf sb(std::span<char>(buf)); sb.sputn("abcdef", 6);
  auto p = sb.pubseekpos(3, std::ios_base::in);
  std::printf("%d %d\n", (int)p, (int)sb.sgetc()); }
