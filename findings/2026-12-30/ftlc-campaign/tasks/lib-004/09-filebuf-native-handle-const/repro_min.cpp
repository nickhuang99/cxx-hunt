// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <fstream>
#include <cstdio>
int main(){ std::filebuf fb; fb.open("/dev/null", std::ios::in);
  const std::filebuf &cfb = fb;
  auto h = cfb.native_handle(); (void)h; printf("const-ok\n"); }
