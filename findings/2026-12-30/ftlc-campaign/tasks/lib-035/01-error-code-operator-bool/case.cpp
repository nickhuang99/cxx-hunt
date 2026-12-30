#include <system_error>
#include <cstdio>
int main(){
  std::error_code ok, bad = std::make_error_code(std::errc::io_error);
  printf("%d %d %d\n", (int)(bool)ok, (int)(bool)bad, bad ? 1 : 0); }
