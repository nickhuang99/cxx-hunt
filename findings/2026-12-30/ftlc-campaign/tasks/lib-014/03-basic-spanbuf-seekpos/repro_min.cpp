// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <spanstream>
#include <cstdio>
int main(){ char buf[9] = "abcdefgh";
  std::spanbuf sb(std::span<char>(buf, 8), std::ios_base::out);
  sb.sputn("ABC", 3);
  auto a = sb.pubseekpos(std::streampos(0), std::ios_base::in);
  auto b = sb.pubseekpos(std::streampos(0), std::ios_base::in | std::ios_base::out);
  auto p = sb.pubseekoff(0, std::ios_base::cur, std::ios_base::out);
  printf("%ld %ld %ld\n", (long)(std::streamoff)a, (long)(std::streamoff)b, (long)(std::streamoff)p); }
