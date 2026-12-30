#include <system_error>
#include <cstdio>
int main(){
  std::error_code zc, ec = std::make_error_code(std::errc::invalid_argument);
  std::error_code other = std::make_error_code(std::errc::timed_out);
  printf("%d %d %d %d\n", (int)(ec == std::errc::invalid_argument), (int)(ec == zc),
          (int)(ec == std::error_condition(std::errc::invalid_argument)),
          (int)(ec != other && ec.category() == std::generic_category())); }
