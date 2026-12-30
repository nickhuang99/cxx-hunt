#include <spanstream>
#include <cstdio>
int main(){ char buf[8] = {};
  std::spanbuf sb(std::ios_base::out);
  std::streambuf* r = sb.pubsetbuf(buf, 6);
  sb.sputn("abc", 3);
  auto sp = sb.span();
  printf("r=%d n=%zu [%.3s]\n", (int)(r == &sb), sp.size(), buf); }
