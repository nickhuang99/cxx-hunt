#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::spanbuf sb; sb.sputn("xy",2);
  auto* r = sb.pubsetbuf(buf, 32);
  std::printf("%d %d\n", (int)(r!=nullptr), (int)(sb.pubseekoff(0,std::ios_base::cur)>=0)); }
