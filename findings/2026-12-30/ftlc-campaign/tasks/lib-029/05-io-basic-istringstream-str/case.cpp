#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::istringstream is{"aa bb"}; is.str("cc"); is >> is.rdbuf();
  std::printf("s=[%s]\n", is.str().c_str()); }
