#include <string>
#include <iostream>
int main() {
  std::string a = std::to_string(42);
  std::string b = std::to_string(-7);
  std::cout << a << " " << b << "\n";
  return (a == "42" && b == "-7") ? 0 : 1;
}
