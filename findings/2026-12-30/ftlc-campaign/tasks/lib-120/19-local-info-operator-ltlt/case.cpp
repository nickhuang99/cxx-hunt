#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_info li{}; li.result = std::chrono::local_info::unique;
  std::ostringstream o; o << li; std::printf("%s\n", o.str().c_str()); }
