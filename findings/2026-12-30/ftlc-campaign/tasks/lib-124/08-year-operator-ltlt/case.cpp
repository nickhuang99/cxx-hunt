#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::year{2024};
  std::printf("%s\n", o.str().c_str()); }
