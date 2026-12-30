#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  auto h = i.native_handle(); (void)h; printf("ok\n"); }
