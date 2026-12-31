#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }
