#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::spanbuf sb(std::span<char>(buf)); sb.sputn("abcdef", 6);
  auto p = sb.pubseekoff(2, std::ios_base::beg, std::ios_base::in);
  std::printf("%d %d\n", (int)p, (int)sb.sbumpc()); }
