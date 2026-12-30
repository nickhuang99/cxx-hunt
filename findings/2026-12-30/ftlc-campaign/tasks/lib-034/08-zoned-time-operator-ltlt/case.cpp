#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  const time_zone* tz = locate_zone("UTC");
  zoned_time z{tz, sys_seconds{seconds{0}}};
  std::ostringstream os; os << z;
  printf("[%s]\n", os.str().c_str()); }
