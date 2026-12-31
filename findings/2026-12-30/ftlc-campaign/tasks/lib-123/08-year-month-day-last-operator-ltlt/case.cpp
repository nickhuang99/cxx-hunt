#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::ostringstream o; o << (2024y/February/last);
  std::printf("%s\n", o.str().c_str()); }
