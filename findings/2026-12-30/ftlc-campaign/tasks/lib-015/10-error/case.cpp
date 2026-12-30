#include <system_error>
#include <exception>
#include <cstdio>
int main(){
  std::error_code ec = std::make_error_code(std::errc::invalid_argument);
  std::exception_ptr ep;
  try { throw 7; } catch (...) { ep = std::current_exception(); }
  int v = 0;
  try { std::rethrow_exception(ep); } catch (int x) { v = x; }
  printf("%d %d %d %d\n", (int)ec.value(), (int)(ec == std::errc::invalid_argument), v, (int)(bool)ec);
}
