// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <fstream>
#include <cstdio>
int main(){ std::filebuf fb; fb.open("/dev/null", std::ios::out);
  auto h = fb.native_handle(); (void)h; printf("ok\n"); }
