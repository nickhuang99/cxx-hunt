#include <system_error>
#include <cstdio>
int main(){
  std::error_condition ok;
  std::error_condition e = std::make_error_condition(std::errc::invalid_argument);
  std::printf("%d %d\n", ok ? 1 : 0, e ? 1 : 0);
  return 0;
}
