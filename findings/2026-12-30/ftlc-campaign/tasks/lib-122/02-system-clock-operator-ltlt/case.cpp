#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::chrono::sys_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }
