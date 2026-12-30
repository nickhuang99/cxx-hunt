#include <fstream>
#include <cstdio>
int main(){ std::filebuf fb; fb.open("/dev/null", std::ios::out);
  auto h = fb.native_handle(); (void)h; printf("ok\n"); }
