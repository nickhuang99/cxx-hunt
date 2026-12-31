// minimal repro: std::chrono::operator<<(file_time) (P1367R0 (C++20))  [std=c++20]
#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }
