#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::month_day_last{std::chrono::March};
  std::printf("%s\n", o.str().c_str()); }
