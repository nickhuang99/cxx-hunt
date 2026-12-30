#include <spanstream>
#include <cstdio>
int main(){ char out_buf[16] = {};
  std::ospanstream ost(std::span<char>(out_buf, 16));
  ost << "C++ " << 23;
  auto sp = ost.span();
  char nb[8] = "new";
  ost.span(std::span<char>(nb, 8));
  ost << "!";
  printf("n=%zu [%.5s] data=%d [%.8s]\n", sp.size(), sp.data(), (int)(sp.data() == out_buf), nb); }
