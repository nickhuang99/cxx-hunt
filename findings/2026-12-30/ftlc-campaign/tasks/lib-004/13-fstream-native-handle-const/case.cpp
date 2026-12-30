#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  const std::fstream &cf = f;
  auto h = cf.native_handle(); (void)h; printf("ok\n"); }
