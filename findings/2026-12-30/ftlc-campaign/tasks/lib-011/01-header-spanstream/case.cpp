#include <spanstream>
#include <cstdio>
int main(){ char buf[32] = {}; std::spanstream ss(buf);
  ss << 42 << " ab";
  char out[16]; ss.getline(out, 16);
  printf("[%s]\n", buf); }
