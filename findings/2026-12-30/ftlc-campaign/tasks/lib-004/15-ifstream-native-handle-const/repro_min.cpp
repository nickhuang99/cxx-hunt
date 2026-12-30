// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  const std::ifstream &ci = i;
  auto h = ci.native_handle(); (void)h; printf("ok\n"); }
