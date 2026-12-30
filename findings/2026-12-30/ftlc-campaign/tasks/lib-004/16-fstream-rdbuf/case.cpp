#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  auto *b = f.rdbuf();
  printf("%d\n", (int)(b != nullptr)); }
