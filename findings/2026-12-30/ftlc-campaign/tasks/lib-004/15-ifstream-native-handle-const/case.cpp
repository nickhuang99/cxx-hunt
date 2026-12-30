#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  const std::ifstream &ci = i;
  auto h = ci.native_handle(); (void)h; printf("ok\n"); }
