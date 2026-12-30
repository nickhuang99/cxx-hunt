// probe (documented limitation, not a bug): zoned_time with a non-UTC zone name.
// ftlc docs/differences.md:97: "std::chrono knows only UTC"; locate_zone throws for other names.
#include <chrono>
#include <cstdio>
#include <string_view>
using namespace std::chrono;
int main(){
  bool threw = false;
  try { zoned_time<seconds> z{std::string_view("America/New_York")}; (void)z; }
  catch (const std::exception&) { threw = true; }
  printf("ny_throw=%d|\n", (int)threw);
  return 0;
}
