#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << (std::chrono::March/std::chrono::Friday[std::chrono::last]);
  std::printf("%s\n", o.str().c_str()); }
