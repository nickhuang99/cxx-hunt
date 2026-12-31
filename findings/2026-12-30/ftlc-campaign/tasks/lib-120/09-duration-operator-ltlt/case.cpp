#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::milliseconds{1500};
  std::printf("%s\n", o.str().c_str()); }
