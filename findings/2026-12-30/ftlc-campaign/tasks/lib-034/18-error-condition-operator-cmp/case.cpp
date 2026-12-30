#include <system_error>
#include <cstdio>
int main(){
  std::error_condition c = std::make_error_condition(std::errc::not_enough_memory);
  std::error_code ec = std::make_error_code(std::errc::not_enough_memory);
  printf("%d %d %d\n", (int)(c == std::errc::not_enough_memory), (int)(c == ec), (int)(c != std::errc::timed_out)); }
