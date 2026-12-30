#include <fstream>
#include <cstdio>
int main(){ std::ofstream o("/dev/null");
  auto *b = o.rdbuf();
  printf("%d\n", (int)(b != nullptr)); }
