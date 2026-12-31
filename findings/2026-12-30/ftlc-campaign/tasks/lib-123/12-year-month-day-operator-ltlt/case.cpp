#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::ostringstream o; o << year_month_day{2024y, March, day{15}};
  std::printf("%s\n", o.str().c_str()); }
