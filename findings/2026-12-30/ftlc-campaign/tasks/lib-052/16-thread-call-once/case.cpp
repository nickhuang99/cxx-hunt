#include <mutex>
#include <iostream>
int main() {
  std::once_flag f;
  int n = 0;
  std::call_once(f, [&]{ n = 42; });
  try { std::call_once(f, [&]{ n = 7; }); }
  catch (const std::system_error&) { std::cout << "se\n"; return 1; }
  std::cout << n << "\n";
  return n == 42 ? 0 : 1;
}
