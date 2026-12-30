#include <strstream>
#include <cstdio>
int main(){ char buf[32]; std::ostrstream os(buf, sizeof(buf)); os << 42 << std::ends;
  printf("[%s]\n", buf); }
