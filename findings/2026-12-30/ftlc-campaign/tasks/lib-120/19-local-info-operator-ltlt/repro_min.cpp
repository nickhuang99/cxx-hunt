// minimal repro: std::chrono::operator<<(local_info) (P1367R0 (C++20))  [std=c++20]
#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_info li{}; li.result = std::chrono::local_info::unique;
  std::ostringstream o; o << li; std::printf("%s\n", o.str().c_str()); }
