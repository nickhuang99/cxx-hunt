#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::March/std::chrono::Friday[2]);
  std::printf("%s\n", o.str().c_str()); }
