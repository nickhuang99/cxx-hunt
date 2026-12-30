// neg: source_location::current() must be evaluated at the CALL SITE (line of the call), not the callee
#include <source_location>
#include <iostream>
static std::source_location at(std::source_location l = std::source_location::current()) { return l; }
int main() {
  auto a = at();                 // line 7
  auto b = at();                 // line 8
  std::cout << (b.line() == a.line() + 1) << "\n";
  return 0;
}
