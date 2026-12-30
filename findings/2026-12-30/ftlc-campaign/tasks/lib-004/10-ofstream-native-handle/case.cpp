#include <fstream>
#include <cstdio>
int main(){ std::ofstream o("/dev/null");
  auto h = o.native_handle(); (void)h; printf("ok\n"); }
