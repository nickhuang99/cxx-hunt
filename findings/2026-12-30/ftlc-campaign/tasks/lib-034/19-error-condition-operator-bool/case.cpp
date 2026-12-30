#include <system_error>
#include <cstdio>
int main(){
  std::error_condition z, c = std::make_error_condition(std::errc::io_error);
  printf("%d %d %d\n", (int)(bool)z, (int)(bool)c, c ? 7 : 9); }
