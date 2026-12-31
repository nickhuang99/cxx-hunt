#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> z{"UTC", sys_seconds{seconds{0}}};
  std::ostringstream o; o << z; std::printf("%s\n", o.str().c_str()); }
