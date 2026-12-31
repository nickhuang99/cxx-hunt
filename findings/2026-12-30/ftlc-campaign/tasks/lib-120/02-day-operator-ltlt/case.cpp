#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::day{7};
  std::printf("%s\n", o.str().c_str()); }
