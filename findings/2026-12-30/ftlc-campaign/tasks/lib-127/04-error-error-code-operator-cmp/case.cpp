#include <system_error>
#include <cstdio>
int main(){
  std::error_code a = std::make_error_code(std::errc::invalid_argument);
  std::error_code b = a;
  std::error_code c = std::make_error_code(std::errc::not_enough_memory);
  std::printf("%d %d\n", a == b ? 1 : 0, a == c ? 1 : 0);
  return 0;
}
