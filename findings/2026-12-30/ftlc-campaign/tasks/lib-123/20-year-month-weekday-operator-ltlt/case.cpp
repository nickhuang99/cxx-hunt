#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::ostringstream o; o << year_month_weekday{2024y, March, Friday[2]};
  std::printf("%s\n", o.str().c_str()); }
