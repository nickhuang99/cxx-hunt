#include <system_error>
#include <iostream>
int main() {
  const std::error_category& c = std::generic_category();
  const std::error_category& s = std::system_category();
  std::cout << c.name() << " " << s.name() << "\n";
  return (c != s) ? 0 : 1;
}
