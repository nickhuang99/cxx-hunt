// minimal repro: from_stream(weekday) rejects a calendar date that determines the weekday
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main() {
  weekday w{};
  std::istringstream is("2024-03-05");        // a Tuesday
  from_stream(is, "%F", w);
  printf("fail=%d wd=%u\n", (int)is.fail(), w.c_encoding());
  weekday w2{};
  std::istringstream js("2024-065");          // day-of-year 65 of 2024 = 2024-03-05
  from_stream(js, "%Y-%j", w2);
  printf("fail2=%d wd2=%u\n", (int)js.fail(), w2.c_encoding());
}
