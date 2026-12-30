// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <fstream>
#include <cstdio>
int main(){ std::ofstream o("/dev/null");
  const std::ofstream &co = o;
  auto h = co.native_handle(); (void)h; printf("ok\n"); }
