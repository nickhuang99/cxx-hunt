// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  auto h = f.native_handle(); (void)h; printf("ok\n"); }
