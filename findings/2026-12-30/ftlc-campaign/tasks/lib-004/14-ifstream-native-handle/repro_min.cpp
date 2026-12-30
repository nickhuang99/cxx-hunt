// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  auto h = i.native_handle(); (void)h; printf("ok\n"); }
