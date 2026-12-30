#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  auto h = f.native_handle(); (void)h; printf("ok\n"); }
