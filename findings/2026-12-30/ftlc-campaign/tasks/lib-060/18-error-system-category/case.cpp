#include <system_error>
#include <iostream>
int main() {
  const std::error_category& s = std::system_category();
  std::error_code ec(2, s);
  std::cout << (ec.category() == s) << " " << (ec.value() == 2) << " " << !ec.message().empty() << "\n";
  return (ec.category() == s && ec.value() == 2 && !ec.message().empty()) ? 0 : 1;
}
