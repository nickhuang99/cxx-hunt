// minimal repro: std::chrono::operator<<(sys_info) (P1367R0 (C++20))  [std=c++20]
#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::chrono::sys_info si{};
  std::ostringstream o; o << si; std::printf("%s\n", o.str().c_str()); }
