#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  auto *b = i.rdbuf();
  printf("%d\n", (int)(b != nullptr)); }
