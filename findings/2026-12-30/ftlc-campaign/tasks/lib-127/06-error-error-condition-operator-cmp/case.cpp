#include <system_error>
#include <cstdio>
int main(){
  std::error_condition a = std::make_error_condition(std::errc::invalid_argument);
  std::error_condition b = a;
  std::error_condition c = std::make_error_condition(std::errc::timed_out);
  std::printf("%d %d\n", a == b ? 1 : 0, a == c ? 1 : 0);
  return 0;
}
