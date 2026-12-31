#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::chrono::sys_info si{};
  std::ostringstream o; o << si; std::printf("%s\n", o.str().c_str()); }
