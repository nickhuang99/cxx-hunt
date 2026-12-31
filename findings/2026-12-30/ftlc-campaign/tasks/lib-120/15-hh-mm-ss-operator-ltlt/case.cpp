#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::hh_mm_ss h{std::chrono::seconds{3661}};
  std::ostringstream o; o << h; std::printf("%s\n", o.str().c_str()); }
