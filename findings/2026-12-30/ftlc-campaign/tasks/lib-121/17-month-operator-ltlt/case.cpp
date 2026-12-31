#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::month{9};
  std::printf("%s\n", o.str().c_str()); }
