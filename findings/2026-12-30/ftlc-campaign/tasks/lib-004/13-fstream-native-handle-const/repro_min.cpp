// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  const std::fstream &cf = f;
  auto h = cf.native_handle(); (void)h; printf("ok\n"); }
