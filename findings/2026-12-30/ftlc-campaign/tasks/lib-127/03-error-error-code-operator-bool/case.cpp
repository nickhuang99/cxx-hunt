#include <system_error>
#include <cstdio>
int main(){
  std::error_code ok;
  std::error_code e = std::make_error_code(std::errc::invalid_argument);
  std::printf("%d %d\n", ok ? 1 : 0, e ? 1 : 0);
  return 0;
}
