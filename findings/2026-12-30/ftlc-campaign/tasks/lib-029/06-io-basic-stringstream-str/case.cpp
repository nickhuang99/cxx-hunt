#include <sstream>
#include <cstdio>
int main(){ std::stringstream ss; ss << "x" << 5;
  auto s = ss.str(); ss.str("");
  std::printf("s=[%s] empty=%d\n", s.c_str(), (int)ss.str().empty()); }
